#include "types.h"
extern short func_80032BF8(int x, int y, const char *text);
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
        func_80032BF8((short)x, (short)y, gMenuButton0800);
        break;
    case 0x100:
        func_80032BF8((short)x, (short)y, gMenuButton0100);
        break;
    case 0x1000:
        func_80032BF8((short)x, (short)y, gMenuButton1000);
        break;
    case 0x4000:
        func_80032BF8((short)x, (short)y, gMenuButton4000);
        break;
    case 0x8000:
        func_80032BF8((short)x, (short)y, gMenuButton8000);
        break;
    case 0x2000:
        func_80032BF8((short)x, (short)y, gMenuButton2000);
        break;
    case 0x10:
        func_80032BF8((short)x, (short)y, gMenuButton0010);
        func_80032BF8((short)x, (short)(y + 8), gMenuButton0010Lower);
        break;
    case 0x40:
        func_80032BF8((short)x, (short)y, gMenuButton0040);
        func_80032BF8((short)x, (short)(y + 8), gMenuButton0040Lower);
        break;
    case 0x80:
        func_80032BF8((short)x, (short)y, gMenuButton0080);
        func_80032BF8((short)x, (short)(y + 8), gMenuButton0080Lower);
        break;
    case 0x20:
        func_80032BF8((short)x, (short)y, gMenuButton0020);
        func_80032BF8((short)x, (short)(y + 8), gMenuButton0020Lower);
        break;
    case 0x4:
        func_80032BF8((short)x, (short)y, gMenuButton0004);
        break;
    case 0x1:
        func_80032BF8((short)x, (short)y, gMenuButton0001);
        break;
    case 0x8:
        func_80032BF8((short)x, (short)y, gMenuButton0008);
        break;
    case 0x2:
        func_80032BF8((short)x, (short)y, gMenuButton0002);
        break;
    }
}
