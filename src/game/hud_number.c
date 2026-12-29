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

extern void GsSortSprite(HudSprite *, void *, int);
extern void *gAimTable;
extern void *gGlyphOrderTable;
extern int gHudNumberDepth;

int drawHudNumber(HudSprite *sprites, int pad, int left, int top, int number) {
    /* FAKE(asm): preserve the original register allocation */
    register int num __asm__("$16");
    register int i __asm__("$17");
    register int x __asm__("$18");
    register int digits __asm__("$19");
    register HudSprite *base __asm__("$20");
    register void *table __asm__("$21");
    register int fixed __asm__("$22");
    register int y __asm__("$23");
    register int value __asm__("$2");
    register int digit __asm__("$3");
    register HudSprite *sprite __asm__("$4");
    register int offset __asm__("$4");
    register void *order __asm__("$5");
    register int depth __asm__("$6");
    int zero;

    base = sprites;
    fixed = pad;
    x = left;
    y = top;
    i = 0;
    num = number;
    value = gHudNumberDepth;
    digits = 0;
    zero = 0;
    if (!value) table = gGlyphOrderTable;
    else table = gAimTable;
    value = 10000;
    __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
    num %= value;
    if (!num) zero = 1;
    if (num >= 1000) {
        value = 1000;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        digit = num / value;
        num %= value;
        offset = i * 36;
        sprite = (HudSprite *)(offset + (int)base);
        value = digit << 2;
        sprite->u = value;
        depth = gHudNumberDepth;
        sprite->x = x;
        sprite->y = y;
        GsSortSprite(sprite, table, depth);
        i++;
        digits++;
        goto forward; /* FAKE(goto): retain the shared branch target */
    }
    if (fixed) {
forward:
        x += 4;
    }
    if (num >= 100) {
        value = 100;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        digit = num / value;
        value = i * 36;
        value += (int)base;
        digits++;
        digit <<= 2;
        ((HudSprite *)value)->u = digit;
    } else {
        value = i * 36;
        value += (int)base;
        ((HudSprite *)value)->u = 0;
    }
    if (digits) {
        offset = i * 9;
        depth = gHudNumberDepth;
        offset <<= 2;
        sprite = (HudSprite *)(offset + (int)base);
        sprite->x = x;
        sprite->y = y;
        GsSortSprite(sprite, table, depth);
        value = 100;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        num %= value;
        i++;
    }
    if (digits || fixed) x += 4;
    if (num >= 10) {
        value = 10;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        digit = num / value;
        value = i * 36;
        value += (int)base;
        digits++;
        digit <<= 2;
        ((HudSprite *)value)->u = digit;
    } else {
        value = i * 36;
        value += (int)base;
        ((HudSprite *)value)->u = 0;
    }
    if (digits) {
        offset = i * 9;
        depth = gHudNumberDepth;
        offset <<= 2;
        sprite = (HudSprite *)(offset + (int)base);
        sprite->x = x;
        sprite->y = y;
        GsSortSprite(sprite, table, depth);
        value = 10;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        num %= value;
        i++;
    }
    if (digits || fixed) x += 4;
    if (num > 0) {
        value = i * 36;
        value += (int)base;
        digit = num << 2;
        ((HudSprite *)value)->u = digit;
        digits++;
    } else {
        value = i * 36;
        value += (int)base;
        ((HudSprite *)value)->u = 0;
        if (zero) digits++;
    }
    if (digits) {
        offset = i * 9;
        depth = gHudNumberDepth;
        offset <<= 2;
        sprite = (HudSprite *)(offset + (int)base);
        sprite->x = x;
        sprite->y = y;
        GsSortSprite(sprite, table, depth);
        x += 4;
    }
    return x;
}
