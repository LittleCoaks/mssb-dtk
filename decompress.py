"""Extract the RELs from each game version's aaaa.dat.

    python decompress.py [VERSION ...]

For every version in orig/ (or the ones named), reads sys/main.dol and files/aaaa.dat and writes menus.rel, game.rel
and debug.rel next to aaaa.dat. Files that already exist are kept.
"""

import struct
import sys
from pathlib import Path

ORIG = Path("orig")

# The DOL has a table of three descriptors, one per REL in this order. Each is four big-endian words: the two bit
# sizes, the compression flag and decompressed size, the offset in aaaa.dat and the compressed size.
REL_NAMES = ["menus.rel", "game.rel", "debug.rel"]
DESCRIPTOR = struct.Struct(">IIII")
LOOKBACK_BITS = 0xB
REPETITION_BITS = 0x4
COMPRESSION_FLAG = 0x4
FIRST_REL_OFFSET = 0x800


def find_rels(dol: bytes, aaaa_size: int) -> list[tuple[int, int, int]]:
    """Return (offset in aaaa.dat, compressed size, size) of each REL."""
    bits = REPETITION_BITS << 8 | LOOKBACK_BITS
    for at in range(0, len(dol) - DESCRIPTOR.size * len(REL_NAMES) + 1, 4):
        rows = [DESCRIPTOR.unpack_from(dol, at + DESCRIPTOR.size * i) for i in range(len(REL_NAMES))]
        if rows[0][2] != FIRST_REL_OFFSET:
            continue
        end = 0
        for row_bits, flag_size, offset, compressed in rows:
            if row_bits != bits or flag_size >> 28 != COMPRESSION_FLAG or offset < end:
                break
            end = offset + compressed
        else:
            if end <= aaaa_size:
                return [(offset, compressed, flag_size & 0xFFFFFFF) for _, flag_size, offset, compressed in rows]
    raise ValueError("no REL table found in main.dol")


class CompressionData:
    def __init__(self, flag:int=None, data:int=None, look_back:int=None, length:int=None) -> None:
        self.flag = flag
        self.data = data
        self.look_back = look_back
        self.length = length
    ORIGINAL_DATA = 1
    REPETITION_DATA = 0
    
    def is_original_data(self):
        return self.flag == self.ORIGINAL_DATA
    
    def is_repeated_data(self):
        return self.flag == self.REPETITION_DATA

    def __str__(self):
        if self.flag == self.ORIGINAL_DATA:
            return f"OriginalData({self.data:02x})"
        elif self.flag == self.REPETITION_DATA:
            return f"RepetitionData(look_back={self.look_back}, length={self.length})"
        else:
            return ""
        
    def __repr__(self) -> str:
        return self.__str__()

class ArchiveDecompressor:
    def __init__(self, buffer:bytearray, lookback_bit_count:int, repetition_bit_count:int, original_size:int=None) -> None:
        self.bytes_to_decompress = bytearray(buffer)
        self.lookback_bit_count = lookback_bit_count
        self.repetition_bit_count = repetition_bit_count
        self.original_size = original_size
        self.__reset_buffer()
    
    @property
    def compressed_size(self):
        return self.__byte_index

    def __read_int(self)->int:
        if(self.__byte_index + 3 >= len(self.bytes_to_decompress)):
            raise ValueError("No more ints to read")

        value = int.from_bytes(self.bytes_to_decompress[self.__byte_index : self.__byte_index + 4], 'big')

        self.__byte_index += 4

        return value

    def __has_bits(self):
        if self.__byte_index >= len(self.bytes_to_decompress) - 1:
            return self.__bit_buffer != 0
        return True

    def __should_keep_decompressing(self, size:int):
        if self.original_size != None:
            return size < self.original_size
        return self.__has_bits()

    def __read_bits(self, bit_count:int):
        # if enough bits in buffer
        if bit_count <= self.__bits_in_buffer:
            # read the bits from the low end
            value = self.__bit_buffer & (2**bit_count - 1)
            # rotate out the bits
            self.__bit_buffer >>= bit_count
            # remove the count of those bits
            self.__bits_in_buffer -= bit_count
        else:
            # else not enough bits,
            # we need a new int
            new_buffer = self.__read_int()
            
            new_bits_needed = bit_count - self.__bits_in_buffer
            # the bits remaining in the buffer will be the high bits for the output data
            value = self.__bit_buffer << new_bits_needed

            self.__bits_in_buffer = 32 - new_bits_needed
            # the bits we're using from the new data will become the low bits of the output data
            value |= (new_buffer & (0xffffffff >> self.__bits_in_buffer))
            # rotate out the data
            self.__bit_buffer = new_buffer >> new_bits_needed

        return value
    
    def __reset_buffer(self):
        self.__byte_index = 0
        self.__bit_buffer = 0
        self.__bits_in_buffer = 0

    def is_valid_decompression(self) -> bool:
        if self.lookback_bit_count == 0 and self.repetition_bit_count == 0:
            return True
        
        self.__reset_buffer()

        written_bit_count = 0

        while self.__should_keep_decompressing(written_bit_count):
            # returns 0 or 1
            head_bit = self.__read_bits(1)
            if head_bit == 0:                
                far_back = self.__read_bits(self.lookback_bit_count)
                repetitions = self.__read_bits(self.repetition_bit_count) + 2
                if far_back >= written_bit_count:
                    # if there is a sequence requested to be read that is before the start of the array, then stop
                    return False
                written_bit_count += repetitions
            else:
                self.__read_bits(8)
                written_bit_count += 1
        return True
    
    def get_compression_instructions(self) -> list[CompressionData]:
        if self.lookback_bit_count == 0 and self.repetition_bit_count == 0:
            return []
        
        self.__reset_buffer()

        written_bit_count = 0
        instructions = []
        while self.__should_keep_decompressing(written_bit_count):
            # returns 0 or 1
            head_bit = self.__read_bits(1)
            if head_bit == 0:                
                far_back = self.__read_bits(self.lookback_bit_count)
                length = self.__read_bits(self.repetition_bit_count) + 2
                if far_back > written_bit_count:
                    # if there is a sequence requested to be read that is before the start of the array, then stop
                    raise ValueError("Invalid data, received too far lookback")

                instructions.append(CompressionData(flag=head_bit, look_back=far_back, length=length))
            else:
                instructions.append(CompressionData(flag=head_bit, data=self.__read_bits(8)))
                length = 1

            written_bit_count += length
        return instructions

    def decompress(self):
        if self.lookback_bit_count == 0 and self.repetition_bit_count == 0:
            if self.original_size != None:
                return self.bytes_to_decompress[:self.original_size]
            else:
                return bytearray()
        
        self.__reset_buffer()

        final_data = bytearray()

        while self.__should_keep_decompressing(len(final_data)):
            # returns 0 or 1
            head_bit = self.__read_bits(1)
            if head_bit == CompressionData.REPETITION_DATA:

                far_back = self.__read_bits(self.lookback_bit_count)
                
                repetitions = self.__read_bits(self.repetition_bit_count) + 2

                if far_back > len(final_data):
                    # if there is a sequence requested to be read that is before the start of the array, then stop
                    raise ValueError("Invalid data, received too far lookback")
                while repetitions != 0:
                    final_data.append(final_data[-1 - far_back])
                    repetitions -= 1
            else:
                final_data.append(self.__read_bits(8))

        return final_data

def extract(version_dir: Path) -> None:
    dol = (version_dir / "sys" / "main.dol").read_bytes()
    aaaa = (version_dir / "files" / "aaaa.dat").read_bytes()
    for name, (offset, compressed, size) in zip(REL_NAMES, find_rels(dol, len(aaaa))):
        output = version_dir / "files" / name
        if output.exists():
            continue
        data = ArchiveDecompressor(aaaa[offset : offset + compressed], LOOKBACK_BITS, REPETITION_BITS, size).decompress()
        output.write_bytes(data[:size])
        print(f"{output}: {size} bytes")


def main() -> None:
    names = sys.argv[1:] or sorted(p.name for p in ORIG.iterdir() if p.is_dir())
    found = 0
    for name in names:
        version_dir = ORIG / name
        if (version_dir / "sys" / "main.dol").exists() and (version_dir / "files" / "aaaa.dat").exists():
            extract(version_dir)
            found += 1
        elif sys.argv[1:]:
            sys.exit(f"{version_dir} needs sys/main.dol and files/aaaa.dat")
    if not found:
        sys.exit("No version in orig/ has both sys/main.dol and files/aaaa.dat")


if __name__ == "__main__":
    main()
