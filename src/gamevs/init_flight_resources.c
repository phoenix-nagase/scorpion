#include "types.h"

extern int gGridModels, gFarGridModels, gTerrainSamples, gTerrainBias, gTerrainCells;
extern int gTerrainSubtiles, gTerrainTiles;
extern int gPlayerModelPack, gOpponentModelPack, gPlayerModels;
extern void initFlightSound(void), relocateTexturePack(void *);

void initFlightResources(void) {
    /* FAKE(asm): preserve the original register allocation */
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");

    initFlightSound();
    relocateTexturePack((void *)0x80100000);
    a = 0x80100000;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    gGridModels = a;
    temp = *(int *)a;
    value = (unsigned)(temp - 4) >> 1;
    gFarGridModels = (value << 2) + a;
    temp = (temp << 2) + a;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    gTerrainSamples = ((int *)temp)[-2];
    value = ((int *)temp)[-1];
    a = ((int *)temp)[-3];
    gTerrainBias = value + 2;
    gTerrainCells = ((int *)temp)[0];
    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
    value = ((int *)temp)[0];
    gTerrainSubtiles = a;
    gTerrainTiles = value + 1024;
    relocateTexturePack((void *)a);
    relocateTexturePack((void *)0x80140000);
    gPlayerModelPack = 0x801F9000;
    gOpponentModelPack = 0x801FC000;
    gPlayerModels = 0x80140000;
}
