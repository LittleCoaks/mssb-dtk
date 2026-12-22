#include "main/movie/movie.h"
#include "main/file/File_0x800a6304.h"

#define ALIGN32(x) (((x) + 31) & ~31)
#define MOVIE_ARAM_COPY_CHUNK 0x4000 // bytes moved from the disc stream to ARAM per preloadMovieAram call

u8 movieAramWriteCount = 0;
u32 movieStreamFileSize = 0;

ARQRequest movieAramReadRequests[2];
ARQRequest movieAramWriteRequests[2];
MovieRing movieAramRing;
MovieBuffer movieRamBuffer;

// mwld lays out a file's commons in first-use order. This unreferenced leaf
// uses them in the target's order before any other function; mwld
// dead-strips it.
static void movieStream_commonOrder(void) {
    movieAramReadRequests[0].owner = 0;
    movieAramWriteRequests[0].owner = 0;
    movieAramRing.busy = MOVIE_RING_IDLE;
    movieRamBuffer.streamSize = 0;
}

void freeMovieStreamAram(void) {
    freeAramLow();
}

static inline BOOL fillMovieBuffer(MovieBuffer* buf, u32 aligned, u32 first, u32 second, u8* wrap) {
    aramReadMovieData((u8*)buf->write, first);
    while (movieAramRing.busy != MOVIE_RING_IDLE) {
    }
    if (second != 0) {
        aramReadMovieData(wrap, second);
        while (movieAramRing.busy != MOVIE_RING_IDLE) {
        }
    }
    if (buf->write + aligned < buf->end) {
        buf->write += first;
    } else {
        buf->write = (u32)buf->block + second;
    }
    buf->available += aligned;
    if (movieAramRing.totalRead > movieStreamFileSize) {
        memset((void*)(buf->write - (movieAramRing.totalRead - movieStreamFileSize)), 0, movieAramRing.totalRead - movieStreamFileSize);
    }
    return TRUE;
}

static inline u32 splitMovieRead(MovieBuffer* buf, u32 aligned, u32* second, u8** wrap) {
    u32 first;

    if (buf->write + aligned > buf->end) {
        first = buf->end - buf->write;
        *wrap = buf->block;
        *second = aligned - first;
    } else {
        first = aligned;
        *wrap = NULL;
        *second = 0;
    }
    return first;
}

static inline BOOL refillMovieBuffer(u32 size) {
    MovieBuffer* buf = &movieRamBuffer;
    u32 aligned = ALIGN32(size);
    u32 first;
    u32 second;
    u8* wrap;

    if (buf->available >= buf->size) {
        return TRUE;
    }
    first = splitMovieRead(buf, aligned, &second, &wrap);
    return fillMovieBuffer(buf, aligned, first, second, wrap);
}

void primeMovieBuffer(void) {
    MovieBuffer* buf = &movieRamBuffer;
    MovieRing* ring = &movieAramRing;

    ring->writePos = ring->start;
    ring->readPos = ring->start;
    ring->totalRead = 0;
    buf->write = (u32)buf->block;
    buf->pos = (u32)buf->block;
    buf->available = 0;
    buf->consumed = 0;
    refillMovieBuffer(buf->size);
}

static inline BOOL sendMovieChunks(u32 size, u32 first, u32 second, u8* src, u8* wrap) {
    if (size >= first) {
        aramWriteMovieData(src, size);
    } else {
        aramWriteMovieData(src, first);
        while (movieAramRing.busy != MOVIE_RING_IDLE) {
        }
        aramWriteMovieData(wrap, second);
    }
    while (movieAramRing.busy != MOVIE_RING_IDLE) {
    }
    if (size != 0) {
        consumeDiskStream(size);
    }
    return TRUE;
}

/* The decoder samples readPtr once with interrupts disabled. */
static inline BOOL streamToAram(u32 size) {
    BOOL enabled;
    u32 first;
    u32 second;
    u8* src;
    u8* wrap;

    while (g_DiskLoader.streamBytesReady < size) {
    }
    enabled = OSDisableInterrupts();
    src = g_DiskLoader.readPtr;
    if (src + size < movieRamBuffer.streamStart + movieRamBuffer.streamSize) {
        first = size;
        wrap = NULL;
        second = 0;
    } else {
        first = (movieRamBuffer.streamStart + movieRamBuffer.streamSize) - src;
        wrap = movieRamBuffer.streamStart;
        second = size - first;
    }
    OSRestoreInterrupts(enabled);
    return sendMovieChunks(size, first, second, src, wrap);
}

BOOL preloadMovieAram(void) {
    MovieRing* ring = &movieAramRing;
    u32 size;

    if (ring->ready != 0) {
        return TRUE;
    }
    if (ring->size > ring->totalWritten + MOVIE_ARAM_COPY_CHUNK) {
        size = MOVIE_ARAM_COPY_CHUNK;
    } else {
        size = ring->size - ring->totalWritten;
    }
    streamToAram(size);
    if (movieAramRing.totalWritten >= ring->size) {
        refillMovieBuffer(movieRamBuffer.size);
        (void)movieAramRing.totalWritten;
        cancelDiskStream();
        while (g_DiskLoader.loadStatus.bytes[1] != DISK_LOAD_NONE_RUNNING) {
        }
        ring->ready = 1;
        return TRUE;
    }
    return TRUE;
}

BOOL isMovieStreamReady(void) {
    return movieAramRing.ready;
}

void consumeMovieBuffer(u32 n) {
    MovieBuffer* buf = &movieRamBuffer;

    buf->pos += n;
    if (buf->pos >= buf->end) {
        buf->pos -= buf->size;
    }
    buf->available -= n;
    buf->consumed += n;
}

BOOL refillMovieRamBuffer(u32 size) {
    MovieBuffer* buf = &movieRamBuffer;
    u32 aligned = ALIGN32(size);
    u32 first;
    u32 second;
    u8* wrap;

    if (buf->available >= buf->size) {
        return TRUE;
    }
    first = splitMovieRead(buf, aligned, &second, &wrap);
    return fillMovieBuffer(buf, aligned, first, second, wrap);
}

BOOL copyMovieStreamToAram(u32 size) {
    BOOL enabled;
    u32 first;
    u32 second;
    u8* src;
    u8* wrap;

    while (g_DiskLoader.streamBytesReady < size) {
    }
    enabled = OSDisableInterrupts();
    if (g_DiskLoader.readPtr + size < movieRamBuffer.streamStart + movieRamBuffer.streamSize) {
        src = g_DiskLoader.readPtr;
        first = size;
        wrap = NULL;
        second = 0;
    } else {
        first = (movieRamBuffer.streamStart + movieRamBuffer.streamSize) - g_DiskLoader.readPtr;
        src = g_DiskLoader.readPtr;
        wrap = movieRamBuffer.streamStart;
        second = size - first;
    }
    OSRestoreInterrupts(enabled);
    return sendMovieChunks(size, first, second, src, wrap);
}

void aramReadMovieData(u8* dest, u32 size) {
    MovieRing* ring = &movieAramRing;
    u32 first;
    u32 second;
    u32 end;

    if (size != 0) {
        end = ring->readPos + size;
        if (end > ring->end) {
            first = ring->end - ring->readPos;
            second = size - first;
        } else {
            first = size;
            second = 0;
        }
        if (second != 0) {
            end = ring->start + second;
        }
        if ((ring->writePos > ring->readPos && end > ring->writePos) ||
            (ring->writePos < ring->readPos && end > ring->writePos && second != 0)) {
            ring->busy = MOVIE_RING_REFUSED;
            return;
        }
        ring->readStep = size;
        ring->busy = MOVIE_RING_READING;
        DCInvalidateRange(dest, first);
        ARQPostRequest(&movieAramReadRequests[0], 0, ARQ_TYPE_ARAM_TO_MRAM, ARQ_PRIORITY_HIGH, ring->readPos, (u32)dest, first,
                       advanceMovieAramRead);
        DCInvalidateRange(dest, first);
        if (second != 0) {
            while (ring->busy != MOVIE_RING_IDLE) {
            }
            ring->busy = MOVIE_RING_READING;
            DCInvalidateRange(dest + first, second);
            ARQPostRequest(&movieAramReadRequests[1], 0, ARQ_TYPE_ARAM_TO_MRAM, ARQ_PRIORITY_HIGH, ring->start, (u32)dest + first,
                           second, advanceMovieAramRead);
            DCInvalidateRange(dest + first, second);
        }
    }
}

void advanceMovieAramRead(u32 request) {
    MovieRing* ring = &movieAramRing;

    ring->readPos += ring->readStep;
    if (ring->readPos >= ring->end) {
        ring->readPos -= ring->size;
    }
    movieAramRing.filled -= ring->readStep;
    movieAramRing.totalRead += ring->readStep;
    movieAramRing.busy = MOVIE_RING_IDLE;
}

void aramWriteMovieData(u8* src, u32 size) {
    MovieRing* ring = &movieAramRing;
    u32 first;
    u32 second;
    u32 end;

    if (ring->writePos + size > ring->end) {
        first = ring->end - ring->writePos;
        second = size - first;
    } else {
        first = size;
        second = 0;
    }
    if (second != 0) {
        end = ring->start + second;
    } else {
        end = ring->writePos + size;
    }
    if ((ring->writePos > ring->readPos && end > ring->readPos && second != 0) ||
        (ring->writePos < ring->readPos && end > ring->readPos)) {
        ring->busy = MOVIE_RING_REFUSED;
        return;
    }
    if (movieAramRing.filled > movieAramRing.size) {
        while (TRUE) {
        }
    }
    ring->writeStep = size;
    movieAramWriteCount++;
    ring->busy = MOVIE_RING_WRITING;
    DCFlushRangeNoSync(src, first);
    ARQPostRequest(&movieAramWriteRequests[0], 0, ARQ_TYPE_MRAM_TO_ARAM, ARQ_PRIORITY_HIGH, (u32)src, ring->writePos, first,
                   advanceMovieAramWrite);
    if (second != 0) {
        while (ring->busy != MOVIE_RING_IDLE) {
        }
        ring->busy = MOVIE_RING_WRITING;
        DCFlushRangeNoSync(src + first, second);
        ARQPostRequest(&movieAramWriteRequests[1], 0, ARQ_TYPE_MRAM_TO_ARAM, ARQ_PRIORITY_HIGH, (u32)src + first, ring->start,
                       second, advanceMovieAramWrite);
    }
}

void advanceMovieAramWrite(u32 request) {
    MovieRing* ring = &movieAramRing;

    ring->writePos += ring->writeStep;
    if (ring->writePos >= ring->end) {
        ring->writePos -= ring->size;
    }
    movieAramRing.totalWritten += ring->writeStep;
    movieAramRing.filled += ring->writeStep;
    movieAramRing.busy = MOVIE_RING_IDLE;
}

void initMovieStream(s32 aramSize, u32 size) {
    MovieRing* ring = &movieAramRing;
    MovieBuffer* buf = &movieRamBuffer;

    movieAramWriteCount = 0;
    memset(ring, 0, sizeof(MovieRing));
    if (aramSize == -1) {
        ring->size = movieStreamFileSize < aramStack.freeBytes ? movieStreamFileSize : aramStack.freeBytes;
    } else {
        ring->size = movieStreamFileSize < aramSize ? movieStreamFileSize : aramSize;
    }
    ring->size = ALIGN32(ring->size);
    ring->readPos = ring->writePos = ring->start = allocAramLow(ring->size);
    ring->end = ring->start + ring->size;
    ARQSetChunkSize(0x1000);
    ARQFlushQueue();
    size = ALIGN32(size);
    buf->streamSize = g_DiskLoader.streamSize;
    buf->streamStart = g_DiskLoader.bufEnd - g_DiskLoader.streamSize;
    buf->streamSize = g_DiskLoader.streamSize;
    buf->block = _OSAllocFromHeap(32, size);
    buf->end = (u32)buf->block + size;
    buf->write = (u32)buf->block;
    buf->pos = (u32)buf->block;
    buf->size = size;
    buf->available = 0;
    buf->consumed = 0;
}
