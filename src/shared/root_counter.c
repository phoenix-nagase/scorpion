#include "types.h"

typedef struct {
    u16 count, pad0, mode, pad1, target, pad2[3];
} HardwareCounter;

extern HardwareCounter *gRootCounters;

int setSoundCounter(int id, u16 target, unsigned flags) {
    int index = id & 0xFFFF;
    int mode = 0x48;

    if (index >= 3)
        return 0;
    gRootCounters[index].mode = 0;
    gRootCounters[index].target = target;
    /* FAKE(asm): finish the timer stores before testing the counter index. */
    __asm__ volatile("" : : : "memory", "$2");
    if ((unsigned)index < 2) {
        if (flags & 16)
            mode |= 1;
        if (!(flags & 1))
            mode |= 0x100;
    } else if (index == 2) {
        if (!(flags & 1))
            mode |= 0x200;
    }
    if (flags & 0x1000)
        mode |= 0x10;
    {
        /* FAKE(asm): keep the second counter base in a0. */
        register HardwareCounter *counter __asm__("$4") = gRootCounters;
        __asm__("" : "=r"(counter) : "0"(counter) : "$2");
        counter[index].mode = mode;
    }
    return 1;
}

int readSoundCounter(int id) {
    /* FAKE(asm): retain the masked counter index in v1. */
    register int index __asm__("$3") = id & 0xFFFF;
    __asm__("" : "=r"(index) : "0"(index));

    if (index >= 3)
        return 0;
    return gRootCounters[index].count;
}
