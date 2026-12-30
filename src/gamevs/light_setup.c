#include "types.h"

extern void scaleMissionColor(int, int, int);
extern void GsSetLightMode(int);
extern void gsSetParallelLight(int, void *);
extern u8 D_800E6CD0;

void initVersusLights(void) {
    (*(int *)((char *)&D_800E6CD0 + 0x0)) = 0x64;
    (*(int *)((char *)&D_800E6CD0 + 0x4)) = 0x64;
    (*(int *)((char *)&D_800E6CD0 + 0x8)) = 0x64;
    (*(u8 *)((char *)&D_800E6CD0 + 0xC)) = 0xFF;
    (*(u8 *)((char *)&D_800E6CD0 + 0xD)) = 0xFF;
    (*(u8 *)((char *)&D_800E6CD0 + 0xE)) = 0xFF;
    gsSetParallelLight(0, &D_800E6CD0);
    (*(int *)((char *)&D_800E6CD0 + 0x10)) = 0x64;
    (*(int *)((char *)&D_800E6CD0 + 0x14)) = 0x64;
    (*(int *)((char *)&D_800E6CD0 + 0x18)) = 0x64;
    (*(u8 *)((char *)&D_800E6CD0 + 0x1C)) = 0;
    (*(u8 *)((char *)&D_800E6CD0 + 0x1D)) = 0;
    (*(u8 *)((char *)&D_800E6CD0 + 0x1E)) = 0;
    gsSetParallelLight(1, &D_800E6CD0 + 0x10);
    (*(int *)((char *)&D_800E6CD0 + 0x20)) = 0x64;
    (*(int *)((char *)&D_800E6CD0 + 0x24)) = 0x64;
    (*(int *)((char *)&D_800E6CD0 + 0x28)) = 0x64;
    (*(u8 *)((char *)&D_800E6CD0 + 0x2C)) = 0;
    (*(u8 *)((char *)&D_800E6CD0 + 0x2D)) = 0;
    (*(u8 *)((char *)&D_800E6CD0 + 0x2E)) = 0;
    gsSetParallelLight(2, &D_800E6CD0 + 0x20);
    scaleMissionColor(0x800, 0x800, 0x800);
    GsSetLightMode(0);
}
