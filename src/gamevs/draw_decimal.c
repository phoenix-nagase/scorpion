#include "types.h"

extern int drawDebugText(u16, u16, char *);

s16 drawDecimal(u16 x, u16 y, int number, u16 digits, u16 options) {
    char text[10];
    /* FAKE(asm): preserve the original register allocation */
    register int result __asm__("$2");
    register int next __asm__("$3");
    register u16 flags __asm__("$11") = options;
    register int zero __asm__("$12");
    register int truncate __asm__("$13");
    register int digit __asm__("$15");
    register u16 i __asm__("$8");
    register int value __asm__("$9") = number;
    register int base __asm__("$10");
    register int original __asm__("$14");
    register char *out __asm__("$6");
    if (digits >= 10) return -1;
    text[9] = 0;
    text[8] = '0';
    out = &text[9];
    original = value;
    __asm__("" : "=r"(original) : "0"(original)); /* FAKE(asm): preserve load and argument order */
    value = original;
    if (original < 0) value = -value;
    i = 0;
    if (digits) {
        base = 10;
        __asm__("" : "=r"(base) : "0"(base)); /* FAKE(asm): preserve load and argument order */
        truncate = flags & 4;
        zero = flags & 1;
        digit = '0';
        do {
            --out;
            if (value) {
                next = value / base;
                *out = value % base + '0';
                value = next;
            } else if (i) {
                if (truncate) {
                    ++out;
                    break;
                }
                if (zero) *out = digit;
                else {
                    result = ' ';
                    *out = result;
                }
            }
            i++;
            __asm__("" : "=r"(digits) : "0"(digits)); /* FAKE(asm): preserve load and argument order */
            result = i;
            next = digits;
        } while ((unsigned)result < (unsigned)next);
    }
    result = flags & 2;
    if (result) *--out = original < 0 ? '-' : '+';
    return drawDebugText(x, y, out);
}
