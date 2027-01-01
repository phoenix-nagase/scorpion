#include "types.h"

extern void initMissionTables(void);
extern void gsDefineBuffers(int, int, int, int);
extern void gsInitGraph(int, int, int, int, s32);
extern void gsInitViewScale(void);
#include "../shared/gs_display.h"
extern unsigned char gDropMatrix;

void initMissionScreen(void) {
    gsInitGraph(0x140, 0xF0, 0, 1, 0);
    gsDefineBuffers(0, 0, 0, 0xF0);
    gGsDisplayEnv.screen[0] = 2;
#ifdef REGION_EUR
    gGsDisplayEnv.screen[1] = 24;
#endif
    gsInitViewScale();
    initMissionTables();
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
}
