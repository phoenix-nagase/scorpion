#include "title_sprite.h"

extern short gTitleFontPage;
extern short gTitleFontClutX;
extern short gTitleFontClutY;
extern short gTitleFontWidth;
extern short gTitleFontHeight;
extern short gTitleFontScale;
extern short gTitleFontU;
extern short gTitleFontV;
extern int gTitleFontRotation;
extern u8 gTitleFontColor;
extern u16 gTitleGlyphCount;
extern TitleSprite gTitleGlyphs[];

void setTitleFont(int page, short u, short v, short w, short h, short cx, short cy, short scale, int rotation, u8 color) {
    gTitleFontPage = GetTPage(0, 0, 960, 0);
    gTitleFontClutX = 32;
    gTitleFontClutY = 483;
    gTitleFontWidth = w;
    gTitleFontHeight = h;
    gTitleFontScale = scale;
    gTitleFontRotation = rotation;
    gTitleFontColor = color;
    gTitleFontU = u;
    gTitleFontV = v;
}

u16 drawTitleString(int x, int y, const char *text) {
    u16 index = gTitleGlyphCount;
    u16 count = 0;
    u8 c;

    while ((c = *text++)) {
        c -= 32;
        if (c) {
            register int el __asm__("$3") = index; /* FAKE(asm): keep the sprite index in v1 */
            __asm__("" : "=r"(c) : "0"(c)); /* FAKE(asm): mask the character again for the texture lookup */
            gTitleGlyphs[el].tpage = gTitleFontPage;
            gTitleGlyphs[el].w = gTitleFontWidth;
            gTitleGlyphs[el].h = gTitleFontHeight;
            gTitleGlyphs[index].u = (c * gTitleFontWidth) % 256 + gTitleFontU;
            gTitleGlyphs[index].v = ((c * gTitleFontWidth + gTitleFontU) / 256) * gTitleFontHeight + gTitleFontV;
            gTitleGlyphs[index].cx = gTitleFontClutX;
            gTitleGlyphs[index].cy = gTitleFontClutY;
            gTitleGlyphs[index].scaleX = gTitleFontScale;
            gTitleGlyphs[index].scaleY = gTitleFontScale;
            gTitleGlyphs[index].rotation = gTitleFontRotation;
            gTitleGlyphs[index].r = gTitleFontColor;
            gTitleGlyphs[index].g = gTitleFontColor;
            gTitleGlyphs[index].b = gTitleFontColor;
            gTitleGlyphs[index].x = x;
            gTitleGlyphs[index].y = y;
            index++;
            count++;
        }
        x += gTitleFontWidth * gTitleFontScale / 4096;
        if (index >= 256) {
            return 0;
        }
    }
    gTitleGlyphCount = index;
    return count;
}

short drawTitleNumber(int x, int y, int value, u16 digits, u16 flags) {
    char buffer[10];
    char *p;
    int original;
    u16 i;
    if (digits > 9) {
        return -1;
    }
    buffer[9] = 0;
    buffer[8] = '0';
    p = &buffer[9];
    original = value;
    value = original < 0 ? -original : original;
    for (i = 0; i < digits; i++) {
        p--;
        if (value != 0) {
            *p = value % 10 + '0';
            value /= 10;
        } else if (i != 0) {
            if (flags & 4) {
                p++;
                break;
            }
            *p = flags & 1 ? '0' : ' ';
        }
    }
    if (flags & 2) {
        *--p = original < 0 ? '-' : '+';
    }
    return drawTitleString((short)x, (short)y, p);
}
