#include "types.h"

extern void drawDebugText(int, int, void *);
extern void drawTextBuffer(void);
extern void gsSortPolygon(void *, s32, int);
extern void updateDebugButtons(void);
extern u8 *gEndingStrings[];
extern unsigned char gEndingScript;
extern unsigned char gEndingLines;
extern unsigned char gSecondEndingLine;
extern s32 gEndingLine;
extern s32 gEndingOffset;
extern unsigned char gEndingBackdrop;
extern s32 gEndingDelay;
extern s32 gEndingChar;
extern s32 gAimTable;
extern s32 gTextBufferIndex;
extern s32 gTextTableIndex;

void drawEndingText(int index) {
    /* FAKE(asm): preserve the original register allocation */
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int ptr __asm__("$4");
    register int line __asm__("$5");
    register int delay __asm__("$6");

    value = gTextTableIndex;
    temp = (int)&gEndingScript;
    gTextBufferIndex = value;
    value = (index << 1) + index;
    value = (value << 2) - index;
    value <<= 1;
    value += temp;
    temp = gEndingOffset;
    value += temp;
    line = *(s8 *)value;
    value = *(s8 *)(value + 1);
    delay = value << 2;
    if (line != -1) {
        value = gEndingLine;
        __asm__("" : : "r"(value) : "$4"); /* FAKE(asm): preserve load and argument order */
        ptr = (int)&gEndingLines;
        __asm__("" : "=r"(ptr) : "0"(ptr)); /* FAKE(asm): preserve load and argument order */
        value &= 1;
        temp = (value << 3) + value;
        temp = (temp << 2) + value;
        temp += ptr;
        value = line << 2;
        ptr = gEndingChar;
        value = *(int *)((int)gEndingStrings + value);
        value += ptr;
        value = *(u8 *)value;
        temp += ptr;
        *(u8 *)temp = value;
        if (value == 0) {
            value = gEndingDelay + 1;
            gEndingDelay = value;
            if (delay < value) {
                gEndingOffset += 2;
                gEndingChar = 0;
                gEndingDelay = 0;
                value = gEndingLine + 1;
                gEndingLine = value;
                if (!(value & 1)) {
                    temp = 0;
                    do {
                        *(&gSecondEndingLine + temp) = 0;
                        *(&gEndingLines + temp) = 0;
                        temp += 1;
                    } while (temp < 0x25);
                }
            }
        } else {
            gEndingChar += 1;
        }
        drawDebugText(0x18, 0xBC, &gEndingLines);
        drawDebugText(0x18, 0xC8, &gSecondEndingLine);
        updateDebugButtons();
        drawTextBuffer();
        if (((*(u8 *)((char *)&gEndingLines + 0x0)) != 0) || ((*(u8 *)((char *)&gEndingLines + 0x25)) != 0) || (gEndingOffset >= 4)) {
            line = gAimTable;
            __asm__("" : : "r"(line) : "$4"); /* FAKE(asm): preserve load and argument order */
            gsSortPolygon(&gEndingBackdrop, line, 1);
        }
    }
}
