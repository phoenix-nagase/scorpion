#include "types.h"
#include "cd_command.h"

void ResetCallback(void);
void resetMdec(int);
int decodeMovieVlc(u32 *, u32 *);
void decodeMovieVlcFallback(u32 *, u32 *);
void startMdecInput(u32 *, unsigned);
void startMdecOutput(u32 *, unsigned);
int waitMdecInput(int);
int waitMdecOutput(int);

void DecDCTReset(int mode) {
    if (!mode)
        ResetCallback();
    resetMdec(mode);
}

unsigned DecDCTBufSize(u16 *buf) {
    return *buf;
}

void DecDCTvlc(u32 *input, u32 *output) {
    if (!decodeMovieVlc(input, output))
        decodeMovieVlcFallback(input, output);
}

void DecDCTin(u32 *buf, int mode) {
    if (mode & 1)
        *buf &= ~0x8000000;
    else
        *buf |= 0x8000000;
    if (mode & 2)
        *buf |= 0x2000000;
    else
        *buf &= ~0x2000000;
    startMdecInput(buf, *(u16 *)buf);
}

void DecDCTout(u32 *buf, int size) {
    startMdecOutput(buf, size);
}

int DecDCTinSync(int mode) {
    return waitMdecInput(mode);
}

int DecDCToutSync(int mode) {
    return waitMdecOutput(mode);
}

void DecDCTinCallback(DmaCallback callback) {
    cdSetInterrupt(0, callback);
}

void DecDCToutCallback(DmaCallback callback) {
    cdSetInterrupt(1, callback);
}
