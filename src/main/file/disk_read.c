#include "main/file/disk_read.h"
#include "main/file/dvd_cancel.h"
#include "Dolphin/os.h"

DataVars gDataDecompressorValues;

#define LZSS_FLAG_SIZE 1
#define LZSS_BYTE_SIZE 8
#define LZSS_MINIMUM_REPETITION_SIZE 2

/*================================================================================*/

#define STRUCT_OFFSET(structName, memberField) \
    (size_t)(&((structName *)NULL)->memberField)

/*================================================================================*/

void SetReadParameters(AssetLoadInstructions *instructions, void *pCompressedData, void *pOutData, BOOL readInSegments)
{
    uint segmentSize;

    gDataDecompressorValues.RepetitionSize = instructions->compressionConstants >> 8;
    gDataDecompressorValues.LookBackSize = instructions->compressionConstants & 0xff;
    gDataDecompressorValues.CachedBytesToRead = gDataDecompressorValues.BytesToRead = instructions->originalDiskSize;

    if (!readInSegments)
    {
        segmentSize = ALIGN_NEXT(instructions->compressedSize, 32);
        gDataDecompressorValues.segmentCount = -1;
    }
    else
    {
        segmentSize = 0x20000;
        gDataDecompressorValues.segmentCount = 0;
    }

    // Set the top of the and bottom of the write to the same output
    gDataDecompressorValues.DataWriteBottom = pOutData;
    gDataDecompressorValues.DataWriteTop =  pOutData;
    gDataDecompressorValues.DataReadBottom = gDataDecompressorValues.CachedDataReadBottom = pCompressedData;

    gDataDecompressorValues.DataReadTop = (u8 *)pCompressedData + segmentSize;
    gDataDecompressorValues.error = 0;
    gDataDecompressorValues.ReadOffset = 0;
    gDataDecompressorValues.BitsInBuffer = 0;
    gDataDecompressorValues.bitBuffer = 0;
    gDataDecompressorValues.compressedFlag = instructions->compressionFlag;
    gDataDecompressorValues.ShouldWriteDataFlag = TRUE;
    OSResumeThread(&gDataDecompressorValues.t);
    return;
}

/*================================================================================*/

static u8 lbl_802E9F80[0x1000];

void StartThreadForReadingFromDisk()
{
    OSCreateThread(&gDataDecompressorValues.t, ReadDataFromDisk, NULL, lbl_802E9F80 + sizeof(lbl_802E9F80), sizeof(lbl_802E9F80), 0x1f, 1);
    OSResumeThread(&gDataDecompressorValues.t);
}

/*================================================================================*/

void *ReadDataFromDisk(void *)
{
    OSInitSemaphore(gDataDecompressorValues.s, 3);
    while (1)
    {
        gDataDecompressorValues.ShouldWriteDataFlag = FALSE;
        OSSuspendThread(&gDataDecompressorValues.t);

        switch (gDataDecompressorValues.compressedFlag - 1)
        {
        case 0:
            DecompressDiskData();
            break;
        }
    }
}

/*================================================================================*/

// Decompresses the game's LZSS stream until BytesToRead reaches 0. A copy that starts before the output buffer,
// or runs past the original size, sets `error` instead.
//
// The asm is what matches the DOL; see the checkpoint for the evidence. In C it reads:
//     if (ReadBits(LZSS_FLAG_SIZE)) {
//         *v->DataWriteTop++ = ReadBits(LZSS_BYTE_SIZE);
//         v->BytesToRead--;
//     } else {
//         lookBack = ReadBits(v->LookBackSize) + 1;
//         repetition = ReadBits(v->RepetitionSize) + LZSS_MINIMUM_REPETITION_SIZE;
//         v->BytesToRead -= repetition;
//         if (v->BytesToRead < 0 | v->DataWriteTop - lookBack < v->DataWriteBottom) { v->error = 1; return; }
//         do { *v->DataWriteTop = v->DataWriteTop[-lookBack]; v->DataWriteTop++; } while (--repetition);
//     }
void DecompressDiskData(void)
{
    register DataVars *v;

    asm {
        lis v, gDataDecompressorValues@ha
        addi v, v, gDataDecompressorValues@l
    }
next:
    // returns 0 or 1
    if (ReadBits(LZSS_FLAG_SIZE))
    {
        // a literal byte
        ReadBits(LZSS_BYTE_SIZE);
        asm {
            lwz r5, DataVars.DataWriteTop(v)
            addi r0, r5, 1
            stw r0, DataVars.DataWriteTop(v)
            stb r3, 0(r5)
            lwz r3, DataVars.BytesToRead(v)
            addi r0, r3, -1
            stw r0, DataVars.BytesToRead(v)
        }
    }
    else
    {
        // a copy of earlier output: r27 is how far back it starts, r6 how many bytes it has
        ReadBits(v->LookBackSize);
        asm { addi r27, r3, 1 }
        ReadBits(v->RepetitionSize);
        asm {
            addi r6, r3, LZSS_MINIMUM_REPETITION_SIZE
            lwz r5, DataVars.BytesToRead(v)
            subf r3, r6, r5
            stw r3, DataVars.BytesToRead(v)
            // r3 = BytesToRead < 0
            srwi r3, r3, 31
            // r0 = DataWriteTop - r27 < DataWriteBottom (unsigned)
            lwz r0, DataVars.DataWriteTop(v)
            lwz r4, DataVars.DataWriteBottom(v)
            subf r0, r27, r0
            xor r0, r4, r0
            cntlzw r0, r0
            slw r0, r4, r0
            srwi r0, r0, 31
            or. r0, r3, r0
            bne bad
            // copy byte by byte, so a copy can repeat its own output
            mtctr r6
            lwz r4, DataVars.DataWriteTop(v)
        loop:
            subf r5, r27, r4
            lbz r0, 0(r5)
            stb r0, 0(r4)
            addi r4, r4, 1
            bdnz loop
            stw r4, DataVars.DataWriteTop(v)
        }
    }
    asm {
        lwz r0, DataVars.BytesToRead(v)
        cmpwi r0, 0
        bne next
    }
    return;
bad:
    asm {
        li r0, 1
        stb r0, DataVars.error(v)
    }
}

/*================================================================================*/

u32 ReadBits(u32 bits)
{
    u32 bitsNeededToRead;
    int interrupts;
    u8 bitsForNextBuffer;
    u32 toReturn;

    if (gDataDecompressorValues.BitsInBuffer >= bits)
    {
        // we have enough bits in the buffer, just cycle them out
        gDataDecompressorValues.BitsInBuffer -= bits;
        // push out the top bits, and then move back to just hold the bottom bits, worse than a mask? maybe faster for cpu
        toReturn = gDataDecompressorValues.bitBuffer << (32 - bits) >> (32 - bits);
        gDataDecompressorValues.bitBuffer >>= bits;
    }
    else
    {
        // not enough bits, figure out how many we need
        bitsNeededToRead = bits - gDataDecompressorValues.BitsInBuffer;
        // the bits left in our buffer will be the top bits of our value
        toReturn = gDataDecompressorValues.bitBuffer << bitsNeededToRead;

        // make sure we have valid data?
        while (!gDataDecompressorValues.ReadOffset && !gDataDecompressorValues.segmentCount)
        {
            // nop
        }

        // read a new u32 into our buffer
        gDataDecompressorValues.bitBuffer = *(u32 *)&gDataDecompressorValues.DataReadBottom[gDataDecompressorValues.ReadOffset];
        // how many bits our next buffer will hold after we remove the rest of the current data
        bitsForNextBuffer = 32 - bitsNeededToRead;
        // push out most of the new bits, and be left with bottom bits of the buffer
        // `or` it into the result
        toReturn |= (gDataDecompressorValues.bitBuffer << bitsForNextBuffer) >> bitsForNextBuffer;

        // update the bit variables
        gDataDecompressorValues.BitsInBuffer = bitsForNextBuffer;
        // cycle out the used bits
        gDataDecompressorValues.bitBuffer >>= bitsNeededToRead;
        // update the read offset
        gDataDecompressorValues.ReadOffset += sizeof(u32);

        // if we've read a full 32Kb
        if (gDataDecompressorValues.ReadOffset == 0x8000)
        {
            // update the read offset by moving the bottom pointer
            gDataDecompressorValues.ReadOffset = 0;
            gDataDecompressorValues.DataReadBottom += 0x8000;
            // If we've read too far, reset the pointer to the bottom of the array
            if (gDataDecompressorValues.DataReadBottom == gDataDecompressorValues.DataReadTop)
            {
                gDataDecompressorValues.DataReadBottom = gDataDecompressorValues.CachedDataReadBottom;
            }
            // signal a thread to update the cache of data to read
            interrupts = OSDisableInterrupts();
            gDataDecompressorValues.segmentCount--;
            OSSignalSemaphore(&gDataDecompressorValues.s);
            OSRestoreInterrupts(interrupts);
        }
    }
    return toReturn;
}

/*================================================================================*/

#define LS(type, off) (*(type*)((u8*)&lbl_803C6CF8 + (off)))

s32 setDiskReadTimeout(u8 enable, s32 count)
{
    s32 prev;

    lbl_803C6CF8.timeoutOn = enable;
    prev = LS(s32, 0x6D0);
    if (enable)
    {
        LS(s32, 0x6D0) = count;
    }
    return prev;
}

void fn_800A6890(u32 request)
{
    if (LS(s32, 0x6F0) == 0)
    {
        LS(u8, 0x714) = 3;
    }
    else
    {
        OSSignalSemaphore((OSSemaphore*)((u8*)&lbl_803C6CF8 + 0x630));
    }
}

void resumeDiskReadThread(u32 request)
{
    OSResumeThread(&lbl_803C6CF8.thread2);
}
