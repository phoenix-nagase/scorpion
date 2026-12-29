#include "types.h"

extern u32 *gCounterIrq;
extern u32 gCounterBits[];

int startSoundCounter(unsigned id) {
    int index = id & 0xFFFF;
    /* FAKE(asm): keep the mask base, interrupt port and offset in separate registers. */
    register u32 *mask __asm__("$4") = gCounterBits;
    register u32 *port __asm__("$5");
    register u32 bits __asm__("$3");

    /* FAKE(asm): keep the mask address out of the indexed load. */
    __asm__("" : "=r"(mask) : "0"(mask));
    bits = index * 4;
    port = gCounterIrq;
    /* FAKE(asm): fetch the port before adding the byte offset. */
    __asm__("" : "=r"(port), "=r"(bits) : "0"(port), "1"(bits));
    bits = *(u32 *)(bits + (u32)mask);
    {
        /* FAKE(asm): reuse a0 for the interrupt mask. */
        register u32 result __asm__("$4") = port[1];
        result |= bits;
        port[1] = result;
    }
    return index < 3;
}
