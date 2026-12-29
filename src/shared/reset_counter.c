#include "types.h"

typedef struct {
    u16 count, pad0, mode, pad1, target, pad2[3];
} HardwareCounter;

extern HardwareCounter *gRootCounters;

int stopSoundCounter(int id) {
    int index = id & 0xFFFF;

    if (index >= 3)
        return 0;
    gRootCounters[index].count = 0;
    return 1;
}
