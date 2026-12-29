#include "cd.h"

extern volatile u16 gDmaState[];
extern volatile u32 *gDmaInterruptReg;
void clearDmaWords(u32 *, u32);
DmaCallback InterruptCallback(int, DmaCallback);
void handleDmaInterrupt(void);
DmaCallback installDmaHandler(int, DmaCallback);
typedef DmaCallback (*DmaSetter)(int, DmaCallback);

DmaSetter startDma(void) {
    clearDmaWords((u32 *)gDmaState, 9);
    *gDmaInterruptReg = 0;
    InterruptCallback(3, handleDmaInterrupt);
    gDmaState[0] = 1;
    return installDmaHandler;
}

void stopDma(void) {
    gDmaState[0] = 0;
    clearDmaWords((u32 *)gDmaState, 9);
    *gDmaInterruptReg = 0;
    InterruptCallback(3, 0);
}
