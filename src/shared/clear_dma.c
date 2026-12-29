#include "types.h"

void clearDmaWords(u32 *dest, u32 count) {
    while (count--) {
        *dest++ = 0;
    }
}
