#include "callback.h"

typedef struct {
    u16 active;
    u16 handling;
    DmaCallback handlers[11];
    u32 flags;
    u32 saved[12];
} InterruptState;

extern volatile InterruptState gCallbackState;
extern volatile u16 *gInterruptMask, *gInterruptStatus;
extern u32 gInterruptStackTop[];
void clearInterruptWords(u32 *, u32);
VBlankSetter startVBlank(void);
Setter startDma(void);
int setjmp(u32 *) __asm__("biosSetJump");
void handleInterrupt(void);
void biosHookEntryInterrupt(volatile u32 *);
void biosFlushCache(CallbackOps *);
void ExitCriticalSection(void);
void EnterCriticalSection(void);
void stopVBlank(void);
void stopDma(void);

void startInterrupts(void) {
    if (gCallbackState.active) return;
    EnterCriticalSection();
    clearInterruptWords((u32 *)&gCallbackState, 25);
    if (setjmp((u32 *)gCallbackState.saved))
        handleInterrupt();
    gCallbackState.active = 1;
    gCallbackOps->vblank = startVBlank();
    gCallbackOps->dma = startDma();
    biosFlushCache(gCallbackOps);
    gCallbackState.saved[1] = (u32)gInterruptStackTop;
    biosHookEntryInterrupt(gCallbackState.saved);
    ExitCriticalSection();
}

void biosReturnFromException(void);

void handleInterrupt(void) {
    u16 pending;
    int i;
    gCallbackState.handling = 1;
    while ((pending = gCallbackState.flags & *gInterruptStatus & *gInterruptMask)) {
        for (i = 0; pending && i < 11; i++, pending >>= 1) {
            if (pending & 1) {
                *gInterruptStatus = ~(1 << i);
                (void)*gInterruptStatus;
                if (gCallbackState.handlers[i])
                    gCallbackState.handlers[i]();
            }
        }
    }
    gCallbackState.handling = 0;
    biosReturnFromException();
}

void biosChangeClearCounter(int, int);

DmaCallback installInterruptHandler(int channel, DmaCallback callback) {
    DmaCallback old = gCallbackState.handlers[channel];
    int mask;

    if (callback != old && gCallbackState.active) {
        mask = *gInterruptMask;
        *gInterruptMask = 0;
        if (callback) {
            gCallbackState.handlers[channel] = callback;
            mask |= 1 << channel;
            gCallbackState.flags |= 1 << channel;
        } else {
            gCallbackState.handlers[channel] = 0;
            mask &= ~(1 << channel);
            gCallbackState.flags &= ~(1 << channel);
        }
        *gInterruptMask = mask;
        switch (channel) {
        case 4: if (callback) biosChangeClearCounter(0, 0); else biosChangeClearCounter(0, 1); break;
        case 5: if (callback) biosChangeClearCounter(1, 0); else biosChangeClearCounter(1, 1); break;
        case 6: if (callback) biosChangeClearCounter(2, 0); else biosChangeClearCounter(2, 1); break;
        }
    }
    return old;
}

void stopInterrupts(void) {
    EnterCriticalSection();
    clearInterruptWords((u32 *)&gCallbackState, 25);
    *gInterruptMask = *gInterruptStatus = 0;
    stopVBlank();
    stopDma();
    ExitCriticalSection();
}
