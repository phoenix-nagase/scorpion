#include "cd.h"

extern volatile u16 gDmaState;
extern DmaCallback volatile gDmaHandlers[];
extern volatile u32 *gDmaInterruptReg;
void clearDmaWords(u32 *, u32);
DmaCallback InterruptCallback(int, DmaCallback);
void handleDmaInterrupt(void);
DmaCallback installDmaHandler(int, DmaCallback);
typedef DmaCallback (*DmaSetter)(int, DmaCallback);
int bootPrintf(const char *, ...);
extern char gDmaErrorFormat[];
int setInterruptMask(int); /* PROTO: full-width mask in the DMA library */

void handleDmaInterrupt(void) {
    u32 pending;
    int i;

    while ((pending = (*gDmaInterruptReg >> 24) & 127)) {
        for (i = 0; pending && i < 7; i++, pending >>= 1) {
            if (pending & 1) {
                *gDmaInterruptReg = (0xFFFFFF | (1 << (i + 24))) & *gDmaInterruptReg;
                *gDmaInterruptReg;
                if (gDmaHandlers[i])
                    gDmaHandlers[i]();
            }
        }
    }
    if ((*gDmaInterruptReg & 0xFF000000) == 0x80000000 || (*gDmaInterruptReg & 0x8000))
        bootPrintf(gDmaErrorFormat, *gDmaInterruptReg);
}

DmaCallback installDmaHandler(int channel, DmaCallback callback) {
    DmaCallback old = gDmaHandlers[channel];
    int mask;

    if (callback != old && gDmaState) {
        mask = setInterruptMask(0);
        if (callback) {
            gDmaHandlers[channel] = callback;
            *gDmaInterruptReg = 0x800000 | (*gDmaInterruptReg & 0xFFFFFF) | (1 << (channel + 16));
        } else {
            gDmaHandlers[channel] = 0;
            *gDmaInterruptReg = ((*gDmaInterruptReg & 0xFFFFFF) | 0x800000) & ~(1 << (channel + 16));
        }
        setInterruptMask(mask);
    }
    return old;
}
