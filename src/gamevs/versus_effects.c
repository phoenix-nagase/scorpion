#include "types.h"

extern void clearObjectHeader(void *);
extern void gsInitCoordinate(int, void *);
extern void initTransform(void *, int);
extern u8 D_8008659C;
extern u8 D_800865A8;
extern u8 D_800865AC;
extern u8 D_800865AE;
extern u8 D_800865B0;
extern u8 D_800865B4;
extern u8 D_800865B8;
extern u8 gPlayerFlightX;
extern u8 D_800DBFA4;
extern u8 D_800DC004;
extern unsigned char gEffects;
extern unsigned char gPlayerFlights;

void initVersusEffects(void) {
    s32 stride;
    s32 i;
    u8 *item, *base;

    initTransform(&gPlayerFlightX, 0x80);
    clearObjectHeader(&gPlayerFlights);
    gsInitCoordinate(0, &D_800DBFA4);
    base = &D_800DC004;
    __asm__("" : "=r"(base) : "0"(base)); /* FAKE(asm): hold the second coordinate as base */
    (*(int *)((char *)base - 0x60)) = 0;
    (*(int *)((char *)base + 0x0)) = 0;
    initTransform(base + 0x304, 0x80);
    clearObjectHeader(base + 0x2BC);
    gsInitCoordinate(0, base + 0x368);
    (*(int *)((char *)base + 0x368)) = 0;
    (*(int *)((char *)base + 0x3C8)) = 0;
    i = 0;
    do {
        __asm__ volatile("# stride" : "=r"(i) : "0"(i)); /* FAKE(asm): keep the shift inside the loop */
        stride = i * 0xA4;
        item = stride + &gEffects;
        (*(int *)((char *)item + 0x68)) = 0;
        (*(int *)((char *)item + 0x34)) = 0;
        (*(int *)((char *)item + 0x38)) = 0;
        (*(u8 *)(item + 0x8C)) = 0;
        (*(int *)((char *)item + 0x30)) = 0;
        *(int *)(&D_8008659C + stride) = 0;
        (*(s16 *)(item + 0x66)) = 0x1000;
        *(s16 *)(&D_800865B8 + stride) = 0x1000;
        (*(u8 *)(item + 0x5E)) = 0x80;
        (*(u8 *)(item + 0x5D)) = 0x80;
        *(&D_800865B0 + stride) = 0x80;
        *(s16 *)(&D_800865A8 + stride) = 0x1C;
        *(s16 *)(&D_800865AC + stride) = 0;
        *(s16 *)(&D_800865AE + stride) = 0x1EB;
        (*(int *)((char *)item + 0x70)) = 0;
        (*(int *)((char *)item + 0x6C)) = 0;
        (*(s16 *)(item + 0x62)) = 0;
        *(s16 *)(&D_800865B4 + stride) = 0;
        i += 1;
    } while (i < 0x40);
}
