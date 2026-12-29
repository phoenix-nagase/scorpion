#include "cd.h"

/* Reset clears 0x419 words, including the interrupt context and stack. */
u16 gCallbackState[2] = {0};
DmaCallback gInterruptHandlers[11] = {0};
u32 gInterruptFlags[2] = {0};
u32 gInterruptStack[0x40B] = {0};

void clearInterruptWords(u32 *dest, u32 count) {
    while (count--) {
        *dest++ = 0;
    }
}
