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

typedef struct {
    u16 count;
    HudSprite sprites[1024];
} VersusTextBuffer;

extern VersusTextBuffer gTextBuffers[];

extern int gTextBufferIndex;

s16 drawDebugText(int start, int y, u8 *text) {
    /* FAKE(asm): preserve the original register allocation */
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int offset __asm__("$4");
    register int ch __asm__("$7");
    register u16 count __asm__("$8");
    register int x __asm__("$9");
    register u16 width __asm__("$10");

    /* Sprite offsets use nine words per glyph plus the count word per buffer. */
    temp = gTextBufferIndex;
    x = start;
    ch = *text;
    count = gTextBuffers[temp].count;
    width = 0;
    text++;
    if (ch) {
        y += (u16)-120;
        do {
            if ((u8)ch >= 'a') ch += (u8)-32;
            ch += (u8)-32;
            value = count;
            temp = gTextBufferIndex;
            offset = value * 9;
            value = temp * 9217;
            offset = (value + offset) << 2;
            value = (u8)ch << 3;
            temp = value;
            if (value < 0) value += 255;
            value = temp - ((value >> 8) << 8);
            *((u8 *)&gTextBuffers[0].sprites[0].u + offset) = value;
            value = count;
            offset = value * 9;
            value = gTextBufferIndex;
            offset <<= 2;
            temp = value * 9217;
            temp = offset + (temp << 2);
            value = ((unsigned)ch >> 2) & 56;
            *((u8 *)&gTextBuffers[0].sprites[0].v + temp) = value - 32;
            temp = gTextBufferIndex;
            count++;
            width++;
            value = temp * 9217;
            offset += value << 2;
            value = x + (u16)-160;
            *(s16 *)((u8 *)&gTextBuffers[0].sprites[0].x + offset) = value;
            *(s16 *)((u8 *)&gTextBuffers[0].sprites[0].y + offset) = y;
            x += 8;
            if (count >= 1024) return -1;
            ch = *text++;
        } while (ch);
    }
    value = gTextBufferIndex;
    gTextBuffers[value].count = count;
    return width << 3;
}
