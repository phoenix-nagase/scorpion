#include "types.h"

extern void SetPolyF4(void *);
extern void SetPolyG4(void *);
extern void SetShadeTex(void *, int);
extern void clearVersusBuffers(void);
extern void gsClearOT(int, int, void *);
extern void gsDefineBuffers(int, int, int, int);
extern void gsInitGraph(int, int, int, int, s32);
extern void gsInitViewScale(void);
extern u8 D_80074A58;
extern s16 D_80085894;
extern u8 D_800E620C;
extern u8 D_800E6210;
extern u8 D_800E6211;
extern u8 D_800E6212;
extern u8 D_800E6300;
extern u8 D_800E6304;
extern u8 D_800E6324;
extern char *gAimTable;
extern unsigned char gDropMatrix;
extern unsigned char gTextOrderTables;

void initRoundScreen(void) {
    void *offset;
    s32 temp_s2;
    s32 buffer;
    register s32 spacing __asm__("$17"); /* FAKE(asm): fix the loop index register */
    u8 blue;

    gsInitGraph(0x140, 0xF0, 0, 1, 0);
    gsDefineBuffers(0, 0, 0, 0xF0);
    (*(int *)((char *)&gTextOrderTables + 0x0)) = 0xB;
    (*(int *)((char *)&gTextOrderTables + 0x4)) = (int)&D_80074A58;
    (*(int *)((char *)&gTextOrderTables + 0x14)) = 0xB;
    (*(int *)((char *)&gTextOrderTables + 0x18)) = (int) (&D_80074A58 + 0x2000);
    (*(int *)((char *)&gTextOrderTables + 0x28)) = 0xB;
    (*(int *)((char *)&gTextOrderTables + 0x2C)) = (int) (&D_80074A58 + 0x4000);
    (*(int *)((char *)&gTextOrderTables + 0x3C)) = 0xB;
    (*(int *)((char *)&gTextOrderTables + 0x40)) = (int) (&D_80074A58 + 0x6000);
    gAimTable = &gTextOrderTables;
    gsClearOT(0, 0, &gTextOrderTables);
    gsClearOT(0, 0, &gTextOrderTables + 0x14);
    gsClearOT(0, 0, &gTextOrderTables + 0x28);
    gsClearOT(0, 0, &gTextOrderTables + 0x3C);
    spacing = 0;
    clearVersusBuffers();
    (*(s16 *)((char *)&gDropMatrix + 0x0)) = 0x1000;
    (*(s16 *)((char *)&gDropMatrix + 0x2)) = 0;
    (*(s16 *)((char *)&gDropMatrix + 0x4)) = 0;
    (*(s16 *)((char *)&gDropMatrix + 0x6)) = 0;
    (*(s16 *)((char *)&gDropMatrix + 0x8)) = 0x1000;
    (*(s16 *)((char *)&gDropMatrix + 0xA)) = 0;
    (*(s16 *)((char *)&gDropMatrix + 0xC)) = 0;
    (*(s16 *)((char *)&gDropMatrix + 0xE)) = 0;
    (*(s16 *)((char *)&gDropMatrix + 0x10)) = 0x1000;
    (*(int *)((char *)&gDropMatrix + 0x14)) = 0;
    (*(int *)((char *)&gDropMatrix + 0x18)) = 0;
    (*(int *)((char *)&gDropMatrix + 0x1C)) = 0;
    gsInitViewScale();
    do {
        temp_s2 = spacing * 24;
        offset = temp_s2 + &D_800E620C;
        SetPolyF4(offset);
        SetShadeTex(offset, 0);
        if (spacing < 5) {
            *(&D_800E6210 + temp_s2) = 0x88;
            *(&D_800E6211 + temp_s2) = 0x53;
            *(&D_800E6212 + temp_s2) = 0x44;
            spacing += 1;
        } else {
            buffer = spacing * 0x18;
            *(&D_800E6210 + buffer) = 0;
            *(&D_800E6211 + buffer) = 0;
            *(&D_800E6212 + buffer) = 0xC0;
            spacing += 1;
        }
    } while (spacing < 0xA);
    SetPolyG4(&D_800E6300);
    SetShadeTex(&D_800E6300, 0);
    SetPolyG4(&D_800E6324);
    SetShadeTex(&D_800E6324, 0);
    (*(u8 *)((char *)&D_800E6304 + 0x0)) = 0xC0;
    (*(u8 *)((char *)&D_800E6304 + 0x1)) = 0xC0;
    (*(u8 *)((char *)&D_800E6304 + 0x2)) = 0xC0;
    (*(u8 *)((char *)&D_800E6304 + 0x8)) = 0xC0;
    (*(u8 *)((char *)&D_800E6304 + 0x9)) = 0xC0;
    (*(u8 *)((char *)&D_800E6304 + 0xA)) = 0xC0;
    (*(u8 *)((char *)&D_800E6304 + 0x18)) = (u8) (*(u8 *)((char *)&D_800E6210 + 0x0));
    (*(u8 *)((char *)&D_800E6304 + 0x10)) = (u8) (*(u8 *)((char *)&D_800E6210 + 0x0));
    (*(u8 *)((char *)&D_800E6304 + 0x19)) = (u8) (*(u8 *)((char *)&D_800E6210 + 0x1));
    (*(u8 *)((char *)&D_800E6304 + 0x11)) = (u8) (*(u8 *)((char *)&D_800E6210 + 0x1));
    blue = *((u8 *)&D_800E6210 + 2);
    (*(u8 *)((char *)&D_800E6304 + 0x24)) = 0xC0;
    (*(u8 *)((char *)&D_800E6304 + 0x25)) = 0xC0;
    (*(u8 *)((char *)&D_800E6304 + 0x26)) = 0xC0;
    (*(u8 *)((char *)&D_800E6304 + 0x2C)) = 0xC0;
    (*(u8 *)((char *)&D_800E6304 + 0x2D)) = 0xC0;
    (*(u8 *)((char *)&D_800E6304 + 0x2E)) = 0xC0;
    (*(u8 *)((char *)&D_800E6304 + 0x34)) = 0;
    (*(u8 *)((char *)&D_800E6304 + 0x35)) = 0;
    (*(u8 *)((char *)&D_800E6304 + 0x36)) = 0xC0;
    (*(u8 *)((char *)&D_800E6304 + 0x3C)) = 0;
    (*(u8 *)((char *)&D_800E6304 + 0x3D)) = 0;
    (*(u8 *)((char *)&D_800E6304 + 0x3E)) = 0xC0;
    (*(u8 *)((char *)&D_800E6304 + 0x1A)) = blue;
    (*(u8 *)((char *)&D_800E6304 + 0x12)) = blue;
    D_80085894 = 2;
}
