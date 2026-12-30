#include "types.h"

extern int gEndingChar, gEndingDelay, gEndingOffset, gEndingLine, gCampaignStage;
extern u8 gEndingLines[], gEndingBackdrop[];
extern void SetPolyF4(void *);
extern void SetSemiTrans(void *, int);

void initEndingText(void) {
    /* FAKE(asm): preserve the original register allocation */
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");

    gEndingChar = 0;
    gEndingDelay = 0;
    gEndingOffset = 0;
    gEndingLine = 0;
    temp = 0;
    do {
        gEndingLines[temp + 37] = 0;
        gEndingLines[temp] = 0;
    } while (++temp < 37);
    SetPolyF4(gEndingBackdrop);
    SetSemiTrans(gEndingBackdrop, 1);
    a = (int)gEndingBackdrop + 4;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    *(u8 *)a = 0;
    *(u8 *)(a + 1) = 0;
    *(u8 *)(a + 2) = 0;
    temp = -144;
    *(s16 *)(a + 4) = temp;
    *(s16 *)(a + 12) = temp;
    temp = gCampaignStage;
    *(s16 *)(a + 8) = 144;
    *(s16 *)(a + 16) = 144;
    *(s16 *)(a + 6) = 64;
    *(s16 *)(a + 10) = 64;
    if (temp != 19) {
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        *(s16 *)(a + 14) = 80;
        *(s16 *)(a + 18) = 80;
    } else {
        value = 92;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        temp = (int)gEndingBackdrop + 18;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        *(s16 *)temp = value;
        *(s16 *)(temp + 4) = value;
    }
}
