#include "cd.h"

typedef struct {
    int reserved;
    DmaCallback (*dma)(int, DmaCallback);
    DmaCallback (*interrupt)(int, DmaCallback);
    void (*reset)(void);
    void (*stop)(void);
    void (*restart)(void);
} CallbackOps;

extern CallbackOps *gCallbackOps;
extern volatile u16 gInInterrupt[]; /* ALIAS: second halfword of gCallbackState */
extern u16 gCallbackState[];
extern volatile u16 *gInterruptMask;

void ResetCallback(void) {
    gCallbackOps->reset();
}

DmaCallback InterruptCallback(int channel, DmaCallback callback) {
    return gCallbackOps->interrupt(channel, callback);
}

DmaCallback cdSetInterrupt(int channel, DmaCallback callback) {
    return gCallbackOps->dma(channel, callback);
}

void RestartCallback(void) {
    gCallbackOps->restart();
}

void StopCallback(void) {
    gCallbackOps->stop();
}

u16 isHandlingInterrupt(void) {
    return gInInterrupt[0];
}

u16 *getCallbackState(void) {
    return gCallbackState;
}

u16 getInterruptMask(void) {
    return *gInterruptMask;
}

u16 setInterruptMask(u16 mask) {
    u16 old = *gInterruptMask;

    *gInterruptMask = mask;
    return old;
}
