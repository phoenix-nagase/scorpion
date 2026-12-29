#include "stream.h"

extern int gStreamMode, gStreamRetry, gStreamRetries, gStreamEnabled, gStreamStart;
extern u32 gStreamEnd;
extern u32 gStreamLimit;
extern DmaCallback gStreamDone;
extern volatile u32 *gStreamDmaInterrupt, *gStreamDmaPriority;
extern volatile u8 *gStreamResponsePort;
extern volatile u32 *gStreamCdDelay, *gStreamCommonDelay, *gStreamMdecDma, *gStreamCdDma;
extern volatile u16 *gStreamIrqStatus, *gStreamIrqMask;
extern u32 gStreamFrame;
extern int gStreamChannel, gStreamState;
extern s16 gStreamChunk;
extern char gStreamBusyFormat[];
extern u16 *gStreamHeader;
extern u32 *gStreamPayload;
int bootPrintf(const char *, ...);
/* PROTO: these calls pass a fourth flag ignored by the three-argument copy. */
void copyStreamWords(u32 *, const u32 *, u32, int);
void runStreamDma(int, unsigned, unsigned, unsigned, unsigned, int, unsigned);

#define RETRY() if (gStreamRetry) gStreamRetries++
#define DISCARD() { \
    gStreamFrame = 0; \
    gStreamChunk = 0; \
    clearPartial(gStreamWriteIndex, gStreamNextIndex - gStreamWriteIndex); \
    gStreamNextIndex = gStreamWriteIndex; \
    STREAM_STATUS(gStreamHeader) = 0; \
}
#define STOP() { \
    *gCdIndexPort = 0; \
    *gCdRequestPort = 0; \
    return; \
}
#define DONE() { \
    gStreamEnabled = 1; \
    if (gStreamDone) gStreamDone(); \
}

static inline void clearPartial(int index, u32 count) {
    int i;

    for (i = 0; i < count; i++) {
        STREAM_CONTROL(&gStreamRing[i + index]) = 0;
    }
}

void cdStreamReady(u8 event, u8 *result) {
    volatile u16 index, status, error;
    u8 reply[8];
    u32 command;
    /* FAKE(asm): fixed registers and empty scheduling barriers preserve
     * the two distinct inlined ring cleanup loops and branch delays. */
    register unsigned zero __asm__("$7");
    unsigned i;
    u32 *out, *in;

    /* FAKE(asm): preserve the starting frame and header registers */
    register int start __asm__("$4");
    register u16 *header __asm__("$3");

    status = error = 0x5555;
    if (gStreamMode && (*gStreamMdecDma & 0x1000000)) {
        gStreamPending = 1;
        RETRY();
        gStreamState = 1;
        return;
    }
    *gCdIndexPort = 0;
    *gCdRequestPort = 0;
    CdReady(1, reply);
    status = reply[0];
    error = reply[1];
    index = *gCdIndexPort;
    if (status & 4) {
        error = *gStreamResponsePort;
        gStreamState = 3;
        return;
    }
    /* FAKE(asm): leave the error branch delay slot empty */
    __asm__("");
    if (gStreamBusy == 1) {
        RETRY();
        gStreamState = 11;
        bootPrintf(gStreamBusyFormat, *gStreamCdDma, *gStreamDmaPriority, *gStreamDmaInterrupt, *gStreamIrqStatus, *gStreamIrqMask);
        return;
    }
    gStreamHeader = (u16 *)&gStreamRing[gStreamNextIndex];
    if (STREAM_STATUS(gStreamHeader)) {
        RETRY();
        gStreamState = 4;
        return;
    }
    *gCdIndexPort = 0;
    *gCdRequestPort = 0x80;
    *gStreamCdDelay = 0x20943;
    *gStreamCommonDelay = 0x1323;
    command = 0x11000000;
    if (gStreamRetry)
        copyStreamWords((u32 *)gStreamHeader, (void *)(gStreamRetry + gStreamRetries * 2048), 8, 0);
    else
        runStreamDma(3, (unsigned)gStreamHeader, 0, 8, command, 0, 0);
    while (*gStreamCdDma & 0x1000000) {}
    *gStreamCdDelay = 0x20843;
    *gStreamCommonDelay = 0x1325;

    if (gStreamEnabled == 1 && (start = gStreamStart)) {
        header = gStreamHeader;
        if (start == header[4]) {
            gStreamEnabled = 0;
        } else {
            STREAM_STATUS(header) = 0;
            RETRY();
            STOP();
        }
    }
    if (STREAM_STATUS(gStreamHeader) != 0x160 || ((gStreamHeader[1] >> 10) & 31) != gStreamChannel) {
        if (gStreamRetry)
            gStreamRetries = 0;
        else
            STREAM_STATUS(gStreamHeader);
        gStreamState = 5;
        STREAM_STATUS(gStreamHeader) = 0;
        STOP();
    }
    if (gStreamChunk != gStreamHeader[2] || (gStreamFrame && gStreamFrame != gStreamHeader[4])) {
        DISCARD();
        RETRY();
        gStreamState = 6;
        STOP();
    }
    if (gStreamHeader[2] == 0) {
        zero = 0;
        /* FAKE(asm): retain a separate zero register for the initial count test */
        __asm__("" : "=r"(zero) : "0"(zero));
        gStreamFrame = STREAM_STATUS(gStreamHeader + 4);
        gStreamChunk = 0;
        if (gStreamEnd && gStreamFrame >= gStreamEnd) {
            {
                /* FAKE(asm): keep the cleanup loop arguments in their original registers */
                register int base __asm__("$6");
                register u32 length __asm__("$5");
                register int k __asm__("$4");
                gStreamFrame = 0;
                gStreamChunk = 0;
                {
                    /* FAKE(asm): keep the two ring indices live until the subtraction */
                    register int write __asm__("$2") = gStreamWriteIndex;
                    register int next __asm__("$3") = gStreamNextIndex;
                    base = write;
                    length = next - write;
                }
                k = 0;
                {
                    /* FAKE(asm): reuse the index register for the count comparison */
                    register unsigned smaller __asm__("$2") = zero < length;
                    if (smaller) {
                        do {
                            STREAM_CONTROL(&gStreamRing[k + base]) = 0;
                        } while (++k < length);
                    }
                }
                gStreamNextIndex = gStreamWriteIndex;
                STREAM_STATUS(gStreamHeader) = 0;
            }
            DONE();
            RETRY();
            gStreamState = 7;
            STOP();
        }
        if ((u32)(gStreamCount - gStreamNextIndex - 1) < gStreamHeader[3]) {
            if (!gStreamEnd) {
                STREAM_STATUS(gStreamHeader) = 1;
                DONE();
                RETRY();
                gStreamState = 8;
                STOP();
            }
            if (gStreamRing->fields[0]) {
                STREAM_STATUS(gStreamHeader) = 0;
                RETRY();
                gStreamState = 9;
                STOP();
            }
            STREAM_STATUS(gStreamHeader) = 1;
            out = gStreamRing->words;
            in = (u32 *)gStreamHeader;
            gStreamNextIndex = 0;
            for (i = 0; i < 8; i++)
                *out++ = *in++;
            gStreamHeader = (u16 *)gStreamRing;
        }
        gStreamWriteIndex = gStreamNextIndex;
    }
    /* FAKE(asm): keep the state store after updating the write index */
    __asm__("");
    gStreamState = 10;
    gStreamChunk++;
    gStreamPayload = (u32 *)(gStreamRing + gStreamCount) + gStreamNextIndex * 504;
    command = 0x11000000;
    if (gStreamMode) {
        *gStreamCdDelay = 0x20943;
        *gStreamCommonDelay = 0x1323;
    } else {
        *gStreamCdDelay = 0x21020843;
        command = 0x11400100;
    }
    if (gStreamHeader[3] - 1 == gStreamHeader[2]) {
        if (gStreamRetry) {
            copyStreamWords(gStreamPayload, (void *)(gStreamRetry + gStreamRetries * 2048 + 32), 504, 1);
            gStreamRetries++;
        } else
            runStreamDma(3, (unsigned)gStreamPayload, 0, 504, command, 1, 0);
        *gStreamCommonDelay = 0x1325;
        gStreamChunk = 0;
        gStreamFrame = 0;
        gStreamBusy = 1;
        gStreamChannel = gStreamLimit;
    } else {
        if (gStreamRetry) {
            copyStreamWords(gStreamPayload, (void *)(gStreamRetry + gStreamRetries * 2048 + 32), 504, 0);
            gStreamRetries++;
        } else
            runStreamDma(3, (unsigned)gStreamPayload, 0, 504, command, 0, 0);
    }
    STREAM_STATUS(gStreamHeader) = 3;
    gStreamNextIndex++;
    if (gStreamRetry && gStreamBusy) {
        STREAM_STATUS(&gStreamRing[gStreamWriteIndex]) = 2;
        gStreamBusy = 0;
        gStreamWriteIndex = gStreamNextIndex;
        if (gStreamCallback) {
            gStreamCallback();
        }
        *gCdIndexPort = 0;
        *gCdRequestPort = 0x80;
    }
}
