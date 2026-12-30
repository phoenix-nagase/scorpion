#include "../tittle/title_sprite.h"

extern u16 *biosKrom2RawAdd(unsigned);
u16 *gSelectionLabelBuffer;
extern u16 gSelectionLabelCodes[];

u16 *lookupLabelGlyph(u8 *str) {
    return biosKrom2RawAdd(str[1] | (str[0] << 8));
}

u16 *expandLabelGlyph(u16 *out, u16 row, u8 color) {
    unsigned i, j;
    u16 bits = ((row << 4) & 0xf0f0) | ((row >> 4) & 0x0f0f);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            *out <<= 4;
            if (bits & 1) *out |= color;
            bits >>= 1;
        }
        out++;
    }
    return out;
}

short uploadLabelGlyphs(short x, short y, u16 *input, u8 color, u16 start) {
    GpuRect rect;
    int end, count;
    u16 *str;
    u16 *glyph;
    int i;
    u16 *cursor;
    rect.x = x;
    rect.y = y;
    rect.w = 4;
    rect.h = 16;
    end = (x + 64) / 64 * 64;
    str = input;
    count = 0;
    while ((glyph = lookupLabelGlyph((u8 *)str)) != (u16 *)-1) {
        if (*str != gSelectionLabelCodes[start + count]) {
            gSelectionLabelCodes[start + count] = *str;
            i = 0;
            cursor = glyph;
            for (; i < 15; i++) {
                gSelectionLabelBuffer = expandLabelGlyph(gSelectionLabelBuffer, *cursor++, color);
            }
            *gSelectionLabelBuffer++ = 0;
            *gSelectionLabelBuffer++ = 0;
            *gSelectionLabelBuffer++ = 0;
            *gSelectionLabelBuffer++ = 0;
            LoadImage(&rect, (u32 *)(gSelectionLabelBuffer - 64));
        }
        if ((rect.x += 4) >= end) {
            rect.x = end - 64;
            rect.y += 16;
        }
        str++;
        count++;
    }
    return count;
}
