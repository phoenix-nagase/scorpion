#include "types.h"

void clearInterruptWords(u32 *dest, u32 count) {
    while (count--) {
        *dest++ = 0;
    }
}
