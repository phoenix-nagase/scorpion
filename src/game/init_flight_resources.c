#include "types.h"

extern int gGridModels, gFarGridModels, gTerrainSamples, gTerrainBias, gTerrainCells;
extern int gTerrainSubtiles, gTerrainTiles, gCampaignStage, gMissionIndex;
extern int gSelectedWingman, gPlayerModels, gWingmanModels, gMissionModels, gFlightRule;
extern void initFlightSound(void), relocateTexturePack(void *);
extern void ClearImage(short *, int, int, int);

void initFlightResources(void) {
    short rect[4];
    u8 mission[] = {0,1,2,3,0,4,5,6,7,8,9,0,10,11,12,0,13,14,15,16};
    /* FAKE(asm): preserve the original register allocation */
    register u8 *map __asm__("$16") = mission;
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");

    initFlightSound();
    rect[0] = 0;
    rect[1] = 0;
    rect[2] = 320;
    rect[3] = 480;
    ClearImage(rect, 0, 0, 0);
    relocateTexturePack((void *)0x80122000);
    a = 0x80122000;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    gGridModels = a;
    temp = *(int *)a;
    value = (unsigned)(temp - 4) >> 1;
    gFarGridModels = (value << 2) + a;
    temp = (temp << 2) + a;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    gTerrainSamples = ((int *)temp)[-2];
    gTerrainBias = ((int *)temp)[-1] + 2;
    gTerrainCells = ((int *)temp)[0];
    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
    value = ((int *)temp)[0];
    a = ((int *)temp)[-3];
    gTerrainTiles = value + 1024;
    value = ((int *)temp)[-1];
    gTerrainSubtiles = a;
    value = *(short *)value;
    gCampaignStage = value;
    map += value;
    __asm__("" : "=r"(map) : "0"(map)); /* FAKE(asm): preserve load and argument order */
    gMissionIndex = *map;
    relocateTexturePack((void *)a);
    relocateTexturePack((void *)0x801C2000);
    relocateTexturePack((void *)0x801F9000);
    if (gSelectedWingman >= 0) relocateTexturePack((void *)0x801FC000);
    gPlayerModels = 0x801F9000;
    value = gSelectedWingman;
    if (value >= 0) value = 0x801FC000;
    else value = 0x801F9000;
    gWingmanModels = value;
    temp = gCampaignStage;
    gMissionModels = 0x801C2000;
    gFlightRule = 0;
    if (temp == 7) gFlightRule = 1;
    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
    if (gCampaignStage == 18) gFlightRule = 2;
}
