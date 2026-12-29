#include "types.h"

void clearVBlankWords(u32 *dest, u32 count) {
    while (count--) {
        *dest++ = 0;
    }
}
