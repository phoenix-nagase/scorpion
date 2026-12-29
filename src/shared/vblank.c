#include "cd.h"

extern volatile u32 *gCounterMode;
extern u16 gVBlankState[];
extern DmaCallback gVBlankHandler;
extern volatile int gVBlankCount;
void ChangeClearPAD(int);
void biosChangeClearCounter(int, int);
void clearVBlankWords(u32 *, u32);
DmaCallback InterruptCallback(int, DmaCallback);
void handleVBlank(void);
DmaCallback installVBlankHandler(DmaCallback);

typedef DmaCallback (*VBlankSetter)(DmaCallback);

VBlankSetter startVBlank(void) {
    *gCounterMode = 0x107;
    ChangeClearPAD(0);
    biosChangeClearCounter(3, 0);
    clearVBlankWords((u32 *)gVBlankState, 2);
    InterruptCallback(0, handleVBlank);
    gVBlankState[0] = 1;
    return installVBlankHandler;
}

void stopVBlank(void) {
    gVBlankState[0] = 0;
    clearVBlankWords((u32 *)gVBlankState, 2);
    InterruptCallback(0, 0);
}

void handleVBlank(void) {
    gVBlankCount++;
    if (gVBlankHandler)
        gVBlankHandler();
}

DmaCallback installVBlankHandler(DmaCallback callback) {
    /* The original leaves the return register unspecified while disabled. */
    DmaCallback old;

    if (gVBlankState[0] && callback != (old = gVBlankHandler))
        gVBlankHandler = callback;
    return old;
}
