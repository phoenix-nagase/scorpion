#include "types.h"

extern void SetPolyF4(void *);
extern void SetPolyG4(void *);
extern void SetShadeTex(void *, int);
extern u8 gUpperSkyColors[], gLowerSkyColors[], gHorizonColors[];
extern u8 gSkyPolys[], gHorizonPolys[];
extern int gCampaignStage;

void initHorizonPolys(void) {
    /* FAKE(asm): preserve the original register allocation */
    register int ptr __asm__("$16");
    register int i __asm__("$17");
    register int offset __asm__("$18");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");
    register int b __asm__("$5");

    i = 0;
    do {
        value = (i << 1) + i;
        offset = value << 3;
        ptr = (int)gSkyPolys;
        __asm__("" : "=r"(ptr) : "0"(ptr)); /* FAKE(asm): preserve load and argument order */
        ptr = offset + ptr;
        SetPolyF4((void *)ptr);
        SetShadeTex((void *)ptr, 1);
        if (i < 5) {
            temp = gCampaignStage;
            value = (temp << 1) + temp;
            value <<= 1;
            value = gUpperSkyColors[value + 0];
            gSkyPolys[offset + 4] = value;
            __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
            temp = gCampaignStage;
            value = (temp << 1) + temp;
            value <<= 1;
            value = gUpperSkyColors[value + 2];
            gSkyPolys[offset + 5] = value;
            __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
            temp = gCampaignStage;
            value = (temp << 1) + temp;
            value <<= 1;
            value = gUpperSkyColors[value + 4];
            gSkyPolys[offset + 6] = value;
        } else {
            temp = gCampaignStage;
            value = (temp << 1) + temp;
            value <<= 1;
            value = gLowerSkyColors[value + 0];
            a = (i << 1) + i;
            a <<= 3;
            gSkyPolys[a + 4] = value;
            __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
            temp = gCampaignStage;
            value = (temp << 1) + temp;
            value <<= 1;
            value = gLowerSkyColors[value + 2];
            gSkyPolys[a + 5] = value;
            __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
            temp = gCampaignStage;
            value = (temp << 1) + temp;
            value <<= 1;
            value = gLowerSkyColors[value + 4];
            gSkyPolys[a + 6] = value;
        }
    } while (++i < 10);

    SetPolyG4(gHorizonPolys);
    SetShadeTex(gHorizonPolys, 1);
    SetPolyG4(gHorizonPolys + 36);
    SetShadeTex(gHorizonPolys + 36, 1);
    temp = gCampaignStage;
    a = (temp << 1) + temp;
    a <<= 1;
    temp = gHorizonColors[a + 0];
    value = (int)gHorizonPolys + 4;
    __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
    *(u8 *)(value + 0) = temp;
    temp = gHorizonColors[a + 2];
    *(u8 *)(value + 1) = temp;
    temp = gHorizonColors[a + 4];
    *(u8 *)(value + 2) = temp;
    temp = gHorizonColors[a + 0];
    *(u8 *)(value + 8) = temp;
    temp = gHorizonColors[a + 2];
    *(u8 *)(value + 9) = temp;
    temp = gHorizonColors[a + 4];
    b = (int)gSkyPolys + 4;
    __asm__("" : "=r"(b) : "0"(b)); /* FAKE(asm): preserve load and argument order */
    *(u8 *)(value + 10) = temp;
    temp = *(u8 *)(b + 0);
    *(u8 *)(value + 24) = temp;
    *(u8 *)(value + 16) = temp;
    temp = *(u8 *)(b + 1);
    *(u8 *)(value + 25) = temp;
    *(u8 *)(value + 17) = temp;
    temp = *(u8 *)(b + 2);
    *(u8 *)(value + 26) = temp;
    *(u8 *)(value + 18) = temp;
    temp = gHorizonColors[a + 0];
    *(u8 *)(value + 36) = temp;
    temp = gHorizonColors[a + 2];
    *(u8 *)(value + 37) = temp;
    temp = gHorizonColors[a + 4];
    *(u8 *)(value + 38) = temp;
    temp = gHorizonColors[a + 0];
    *(u8 *)(value + 44) = temp;
    temp = gHorizonColors[a + 2];
    *(u8 *)(value + 45) = temp;
    temp = gHorizonColors[a + 4];
    *(u8 *)(value + 46) = temp;
    temp = *(u8 *)(b + 120);
    *(u8 *)(value + 60) = temp;
    *(u8 *)(value + 52) = temp;
    temp = *(u8 *)(b + 121);
    *(u8 *)(value + 61) = temp;
    *(u8 *)(value + 53) = temp;
    temp = *(u8 *)(b + 122);
    *(u8 *)(value + 62) = temp;
    *(u8 *)(value + 54) = temp;
}
