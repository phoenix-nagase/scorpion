#include "callback.h"

typedef struct {
    u16 active;
    u16 handling;
    DmaCallback handlers[11];
    u32 flags;
    u32 saved[1036];
} InterruptState;
extern volatile InterruptState gCallbackState;
extern volatile u16 *gInterruptMask, *gInterruptStatus;
extern volatile u32 *gDmaPriority;
void clearInterruptWords(u32 *, u32);
extern volatile u16 *gCounter0Mode, *gCounter1Mode, *gCounter2Mode;
extern volatile u32 gInterruptStack[];
VBlankSetter startVBlank(void);
Setter startDma(void);
int biosSetJump(u32 *);
void handleInterrupt(void);
/* PROTO: the saved context resides in volatile interrupt storage. */
void biosHookEntryInterrupt(volatile u32 *);
void biosFlushCache(CallbackOps *);
void ExitCriticalSection(void);

/* ALIAS: access the first halfword independently of the saved context. */
extern volatile u16 activeFlag __asm__("gCallbackState");

void startInterrupts(void) {
    if (gCallbackState.active) return;
    *gInterruptStatus = *gInterruptMask = 0;
    *gDmaPriority = 0xbbbbbbbb;
    *gCounter0Mode = *gCounter1Mode = *gCounter2Mode = 0;
    *gCounter0Mode = *gCounter1Mode = *gCounter2Mode = 0;
    clearInterruptWords((u32 *)&gCallbackState, 0x419);
    if (biosSetJump((u32 *)gCallbackState.saved))
        handleInterrupt();
    gInterruptStack[0] = (u32)&gInterruptStack[1015];
    /* ALIAS: the saved stack pointer follows the BIOS return address. */
    biosHookEntryInterrupt((volatile u32 *)((u32)gInterruptStack - sizeof(u32)));
    activeFlag = 1;
    gCallbackOps->vblank = startVBlank();
    gCallbackOps->dma = startDma();
    biosFlushCache(gCallbackOps);
    ExitCriticalSection();
}

extern int gInterruptRetries;
extern char gPendingInterruptFormat[];
int bootPrintf(const char *, ...);
void biosReturnFromException(void);

void handleInterrupt(void) {
    u16 pending;
    int i;
    gCallbackState.handling = 1;
    while ((pending = gCallbackState.flags & *gInterruptStatus & *gInterruptMask)) {
        for (i = 0; pending && i < 11; i++, pending >>= 1) {
            if (pending & 1) {
                *gInterruptStatus = ~(1 << i);
                if (gCallbackState.handlers[i])
                    gCallbackState.handlers[i]();
            }
        }
    }
    if (*gInterruptStatus & *gInterruptMask) {
        if (gInterruptRetries++ > 2048) {
            bootPrintf(gPendingInterruptFormat, *gInterruptStatus, *gInterruptMask);
            gInterruptRetries = 0;
            *gInterruptStatus = 0;
        }
    } else {
        gInterruptRetries = 0;
    }
    gCallbackState.handling = 0;
    biosReturnFromException();
}

void ChangeClearPAD(int);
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
        if (channel == 0) {
            ChangeClearPAD(!callback);
            biosChangeClearCounter(3, !callback);
        }
        if (channel == 4) biosChangeClearCounter(0, !callback);
        if (channel == 5) biosChangeClearCounter(1, !callback);
        if (channel == 6) biosChangeClearCounter(2, !callback);
        *gInterruptMask = mask;
    }
    return old;
}

void EnterCriticalSection(void);
void biosResetEntryInterrupt(void);

void stopInterrupts(void) {
    EnterCriticalSection();
    *gInterruptStatus = *gInterruptMask = 0;
    *gDmaPriority &= 0x77777777;
    biosResetEntryInterrupt();
    clearInterruptWords((u32 *)&gCallbackState, 0x419);
}
