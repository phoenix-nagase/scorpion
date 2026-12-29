#include "gpu.h"

u16 GetTPage(int depth, int blend, int x, int y) {
    if (!GetGraphType()) {
        return ((depth & 3) << 7) | ((blend & 3) << 5) | ((y & 0x100) >> 4) | ((x & 0x3ff) >> 6);
    }
    return ((depth & 3) << 9) | ((blend & 3) << 7) | ((y & 0x300) >> 3) | ((x & 0x3ff) >> 6);
}
