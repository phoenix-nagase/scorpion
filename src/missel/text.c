#include "../tittle/title_sprite.h"

typedef struct { u16 count; TitleSprite glyphs[1024]; } CharacterList;
extern CharacterList gTitleCharacters;

short func_80028160(short x, short y, const char *text) {
    u16 index = gTitleCharacters.count;
    u16 count = 0;
    int c;
    unsigned code;

    while ((c = (u8)*text++)) {
        if ((u8)(c - 'a') < 26) c -= 32;
        c -= 32;
        code = c & 255;
        if (code < 32) {
            gTitleCharacters.glyphs[index].tpage = 24;
            gTitleCharacters.glyphs[index].u = (u8)c * 16 % 256;
            gTitleCharacters.glyphs[index].v = (code / 16 - 2) * 16;
        } else {
            gTitleCharacters.glyphs[index].tpage = 25;
            gTitleCharacters.glyphs[index].u = (u8)c * 16 % 256;
            gTitleCharacters.glyphs[index].v = (code / 16 - 4) * 16;
        }
        gTitleCharacters.glyphs[index].x = x - 320;
        gTitleCharacters.glyphs[index].y = y - 240;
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
    return (short)func_80028160((short)x, (short)y, p);
}

short drawMenuHex(short x, short y, int value, u16 digits) {
    char buffer[9]; /* Retail callers must keep the width below nine. */
    char alphabet[16] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'A', 'B', 'C', 'D', 'E', 'F'};
    char *p;
    u16 i;
    if (digits > 9) return -1;
    buffer[8] = 0;
    p = &buffer[8];
    for (i = 0; i < digits; i++) {
        *--p = alphabet[value & 15];
        value >>= 4;
    }
    return (short)func_80028160((short)x, (short)y, p);
}

extern const char gMenuButton0004[];
extern const char gMenuButton0001[];
extern const char gMenuButton0008[];
extern const char gMenuButton0002[];
extern const char gMenuButton1000[];
extern const char gMenuButton4000[];
extern const char gMenuButton8000[];
extern const char gMenuButton2000[];
extern const char gMenuButton0100[];
extern const char gMenuButton0800[];
extern const char gMenuButton0080[];
extern const char gMenuButton0080Lower[];
extern const char gMenuButton0010[];
extern const char gMenuButton0010Lower[];
extern const char gMenuButton0040[];
extern const char gMenuButton0040Lower[];
extern const char gMenuButton0020[];
extern const char gMenuButton0020Lower[];

void drawMenuButton(int x, int y, int key) {
    switch (key) {
    case 0x800:
        func_80028160((short)x, (short)y, gMenuButton0800);
        break;
    case 0x100:
        func_80028160((short)x, (short)y, gMenuButton0100);
        break;
    case 0x1000:
        func_80028160((short)x, (short)y, gMenuButton1000);
        break;
    case 0x4000:
        func_80028160((short)x, (short)y, gMenuButton4000);
        break;
    case 0x8000:
        func_80028160((short)x, (short)y, gMenuButton8000);
        break;
    case 0x2000:
        func_80028160((short)x, (short)y, gMenuButton2000);
        break;
    case 0x10:
        func_80028160((short)x, (short)y, gMenuButton0010);
        func_80028160((short)x, (short)(y + 8), gMenuButton0010Lower);
        break;
    case 0x40:
        func_80028160((short)x, (short)y, gMenuButton0040);
        func_80028160((short)x, (short)(y + 8), gMenuButton0040Lower);
        break;
    case 0x80:
        func_80028160((short)x, (short)y, gMenuButton0080);
        func_80028160((short)x, (short)(y + 8), gMenuButton0080Lower);
        break;
    case 0x20:
        func_80028160((short)x, (short)y, gMenuButton0020);
        func_80028160((short)x, (short)(y + 8), gMenuButton0020Lower);
        break;
    case 0x4:
        func_80028160((short)x, (short)y, gMenuButton0004);
        break;
    case 0x1:
        func_80028160((short)x, (short)y, gMenuButton0001);
        break;
    case 0x8:
        func_80028160((short)x, (short)y, gMenuButton0008);
        break;
    case 0x2:
        func_80028160((short)x, (short)y, gMenuButton0002);
        break;
    }
}
