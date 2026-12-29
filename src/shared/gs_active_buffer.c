#include "types.h"

extern u16 gGsBufferIndex;

int gsActiveBuffer(void) {
    return gGsBufferIndex;
}
