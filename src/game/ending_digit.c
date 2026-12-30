#include "types.h"

extern u8 gGlyphQueue[], gEndingDigitUV[];
extern int gQueuedGlyphs;

void queueEndingDigit(int x, int y, int digit) {
    /* FAKE(asm): preserve the original register allocation */
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int entry __asm__("$7");
    register int count __asm__("$6");

    temp = gQueuedGlyphs;
    entry = digit << 1;
    value = (temp << 2) + temp;
    value <<= 3;
    temp = 1;
    gGlyphQueue[value] = temp;
    value = gQueuedGlyphs;
    entry += digit;
    entry <<= 1;
    temp = (value << 2) + value;
    value = gEndingDigitUV[entry];
    temp <<= 3;
    gGlyphQueue[temp + 18] = value;
    temp = gQueuedGlyphs;
    value = (temp << 2) + temp;
    temp = gEndingDigitUV[entry + 2];
    x -= 160;
    value <<= 3;
    gGlyphQueue[value + 19] = temp;
    count = gQueuedGlyphs;
    y -= 120;
    temp = *(u16 *)(gEndingDigitUV + entry + 4);
    value = (count << 2) + count;
    value <<= 3;
    *(u16 *)(gGlyphQueue + value + 12) = temp;
    *(s16 *)(gGlyphQueue + value + 8) = x;
    *(s16 *)(gGlyphQueue + value + 10) = y;
    gQueuedGlyphs = count + 1;
}
