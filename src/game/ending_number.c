#include "types.h"

extern u8 gGlyphQueue[], gEndingDigitUV[];
extern int gQueuedGlyphs;
extern void queueEndingDigit(int, int, int);

void queueEndingNumber(int x, int y, int number, int showZero) {
    /* FAKE(asm): preserve the original register allocation */
    register int digit __asm__("$16");
    register int i __asm__("$17");
    register int divisor __asm__("$18");
    register int rest __asm__("$19");
    register int right __asm__("$20") = x;
    register int top __asm__("$21") = y;
    register int negative __asm__("$22");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int entry __asm__("$4");
    register int count __asm__("$5");

    rest = number;
    divisor = 1000000000;
    temp = 0;
    negative = 0;
    if (!rest && showZero) {
        queueEndingDigit(x, y, 0);
        return;
    }
    i = 9;
    if (rest < 0) {
        negative = 1;
        rest = -rest;
    }
    do {
        digit = rest / divisor;
        rest %= divisor;
        value = 10;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        divisor /= value;
        if (digit || temp) {
            if (!temp && negative) queueEndingDigit(right - ((i + 1) << 3), top, 33);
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
            value <<= 3;
            gGlyphQueue[value + 19] = temp;
            count = gQueuedGlyphs;
            value = *(u16 *)(gEndingDigitUV + entry + 4);
            temp = (count << 2) + count;
            temp <<= 3;
            *(u16 *)(gGlyphQueue + temp + 12) = value;
            value = i << 3;
            value += 160;
            value = right - value;
            *(s16 *)(gGlyphQueue + temp + 8) = value;
            value = top - 120;
            *(s16 *)(gGlyphQueue + temp + 10) = value;
            temp = 1;
            gQueuedGlyphs = count + 1;
        }
    } while (--i >= 0);
}
