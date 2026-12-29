#include "types.h"

u16 GetClut(int x, int y) {
    return (y << 6) | ((x >> 4) & 0x3F);
}
