#include "title_sprite.h"

typedef struct { u16 count; TitleSprite glyphs[1024]; } CharacterList;
extern CharacterList gTitleCharacters;

short func_80032BF8(short x, short y, const char *text) {
    u16 index = gTitleCharacters.count;
    u16 count = 0;
    int c;

    while ((c = (u8)*text++)) {
        if ((u8)(c - 'a') < 26) c -= 32;
        c -= 32;
        if ((c & 255) < 32U) {
            gTitleCharacters.glyphs[index].tpage = 24;
            gTitleCharacters.glyphs[index].u = (u8)c * 16 % 256;
            gTitleCharacters.glyphs[index].v = ((u8)c / 16 - 2) * 16;
        } else {
            gTitleCharacters.glyphs[index].tpage = 25;
            gTitleCharacters.glyphs[index].u = (u8)c * 16 % 256;
            gTitleCharacters.glyphs[index].v = ((u8)c / 16 - 4) * 16;
        }
        gTitleCharacters.glyphs[index].x = x;
        gTitleCharacters.glyphs[index].y = y;
        x += 16;
        index++;
        count++;
        if (index >= 1024) return -1;
    }
    gTitleCharacters.count = index;
    return count * 16;
}

short drawMenuDecimal(int x, int y, int value, u16 digits, u16 flags) {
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
    return (short)func_80032BF8((short)x, (short)y, p);
}
