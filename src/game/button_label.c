#include "types.h"

extern int drawDebugText(int, int, char *);
extern char gButtonL1[];
extern char gButtonL2[];
extern char gButtonR1[];
extern char gButtonR2[];
extern char gButtonUp[];
extern char gButtonDown[];
extern char gButtonLeft[];
extern char gButtonRight[];
extern char gButtonSelect[];
extern char gButtonStart[];
extern char gButtonSquareTop[];
extern char gButtonSquareBottom[];
extern char gButtonTriangleTop[];
extern char gButtonTriangleBottom[];
extern char gButtonCrossTop[];
extern char gButtonCrossBottom[];
extern char gButtonCircleTop[];
extern char gButtonCircleBottom[];

void drawButtonLabel(u16 x, u16 y, int button) {
    switch (button) {
    case 0x800:
        drawDebugText(x, y, gButtonStart);
        __asm__("" : : "i"(0x800)); /* FAKE(asm): keep each button call separate */
        break;
    case 0x100:
        drawDebugText(x, y, gButtonSelect);
        __asm__("" : : "i"(0x100)); /* FAKE(asm): keep each button call separate */
        break;
    case 0x1000:
        drawDebugText(x, y, gButtonUp);
        __asm__("" : : "i"(0x1000)); /* FAKE(asm): keep each button call separate */
        break;
    case 0x4000:
        drawDebugText(x, y, gButtonDown);
        __asm__("" : : "i"(0x4000)); /* FAKE(asm): keep each button call separate */
        break;
    case 0x8000:
        drawDebugText(x, y, gButtonLeft);
        __asm__("" : : "i"(0x8000)); /* FAKE(asm): keep each button call separate */
        break;
    case 0x2000:
        drawDebugText(x, y, gButtonRight);
        __asm__("" : : "i"(0x2000)); /* FAKE(asm): keep each button call separate */
        break;
    case 0x10:
        drawDebugText(x, y, gButtonTriangleTop);
        drawDebugText(x, y + 8, gButtonTriangleBottom);
        __asm__("" : : "i"(0x10)); /* FAKE(asm): keep each button call separate */
        break;
    case 0x40:
        drawDebugText(x, y, gButtonCrossTop);
        drawDebugText(x, y + 8, gButtonCrossBottom);
        __asm__("" : : "i"(0x40)); /* FAKE(asm): keep each button call separate */
        break;
    case 0x80:
        drawDebugText(x, y, gButtonSquareTop);
        drawDebugText(x, y + 8, gButtonSquareBottom);
        __asm__("" : : "i"(0x80)); /* FAKE(asm): keep each button call separate */
        break;
    case 0x20:
        drawDebugText(x, y, gButtonCircleTop);
        drawDebugText(x, y + 8, gButtonCircleBottom);
        __asm__("" : : "i"(0x20)); /* FAKE(asm): keep each button call separate */
        break;
    case 0x4:
        drawDebugText(x, y, gButtonL1);
        __asm__("" : : "i"(0x4)); /* FAKE(asm): keep each button call separate */
        break;
    case 0x1:
        drawDebugText(x, y, gButtonL2);
        __asm__("" : : "i"(0x1)); /* FAKE(asm): keep each button call separate */
        break;
    case 0x8:
        drawDebugText(x, y, gButtonR1);
        __asm__("" : : "i"(0x8)); /* FAKE(asm): keep each button call separate */
        break;
    case 0x2:
        drawDebugText(x, y, gButtonR2);
        __asm__("" : : "i"(0x2)); /* FAKE(asm): keep each button call separate */
        break;
    }
}
