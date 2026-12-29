#include "types.h"

extern u8 gDiscMix[];

void fadeDiscMix(void) {
    /* Adding 255 decrements each nonzero byte with wraparound. */
    if (gDiscMix[0]) gDiscMix[0] += 255;
    if (gDiscMix[1]) gDiscMix[1] += 255;
    if (gDiscMix[2]) gDiscMix[2] += 255;
    if (gDiscMix[3]) gDiscMix[3] += 255;
}
