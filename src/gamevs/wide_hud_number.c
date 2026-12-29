#include "types.h"

typedef struct {
    u32 attribute;
    s16 x, y;
    u16 w, h;
    u16 tpage;
    u8 u, v;
    s16 cx, cy;
    u8 r, g, b, pad;
    s16 mx, my;
    s16 scalex, scaley;
    s32 rotate;
} HudSprite;

extern void *gAimTable;
extern void GsSortSprite(HudSprite *, void *, int);

int drawWideHudNumber(HudSprite *sprites, int width, int fill, int left, int top, int amount) {
    volatile int fixed, gap; /* FAKE(pad): leave a gap before the flag */ /* FAKE(volatile): spill fill to its incoming slot */
    struct { int flag, pad[2]; } slot; /* FAKE(pad): preserve the original local frame */
    int y;
    /* FAKE(asm): preserve the original register allocation */
    register int t __asm__("$8");
    register int num __asm__("$16");
    register int divisor __asm__("$17");
    register int index __asm__("$18");
    register int i __asm__("$19");
    register int x __asm__("$20");
    register int count __asm__("$21");
    register int base __asm__("$22");
    register int length __asm__("$23");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");
    register void *table __asm__("$5");

    base = (int)sprites;
    length = width;
    fixed = fill;
    x = left;
    count = 0;
    divisor = 1;
    i = 0;
    num = amount;
    __asm__("" : "=r"(num), "=r"(i) : "0"(num), "1"(i)); /* FAKE(asm): preserve load and argument order */
    y = top;
    index = 0;
    t = !num;
    __asm__("" : "=r"(t) : "0"(t)); /* FAKE(asm): preserve load and argument order */
    slot.flag = t;
    if (length > 0) do {
        value = divisor * 5;
        divisor = value << 1;
    } while (++i < length);
    __asm__("" : : "m"(slot)); /* FAKE(asm): preserve load and argument order */
    for (i = 1; i < length; i++) {
        num %= divisor;
        value = 10;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        divisor /= value;
        a = index << 3;
        if (num >= divisor) {
            value = num / divisor;
            num %= divisor;
            a += index;
            a <<= 2;
            a += base;
            value <<= 2;
            ((HudSprite *)a)->u = value;
            table = gAimTable;
            ((HudSprite *)a)->x = x;
            ((HudSprite *)a)->y = y;
            GsSortSprite((HudSprite *)a, table, 1);
            index++;
            count++;
        } else {
            t = fixed;
            if (!t) continue;
            if (count) {
                a = index * 36;
                a += base;
                ((HudSprite *)a)->u = 0;
                table = gAimTable;
                ((HudSprite *)a)->x = x;
                ((HudSprite *)a)->y = y;
                GsSortSprite((HudSprite *)a, table, 1);
                index++;
                value = 100;
                __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
                num %= value;
            }
        }
        x += 4;
    }
    value = 10;
    __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
    num %= value;
    if (num > 0) {
        value = index * 36;
        value += base;
        temp = num << 2;
        ((HudSprite *)value)->u = temp;
        count++;
    } else {
        value = index * 36;
        value += base;
        ((HudSprite *)value)->u = 0;
        t = slot.flag;
        if (t) count++;
    }
    if (count) {
        a = index * 9;
        table = gAimTable;
        a <<= 2;
        a += base;
        ((HudSprite *)a)->x = x;
        ((HudSprite *)a)->y = y;
        GsSortSprite((HudSprite *)a, table, 1);
        x += 4;
    }
    return x;
}
