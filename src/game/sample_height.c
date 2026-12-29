#include "types.h"

typedef struct { int x, y, z; } Position;
extern u8 *gTerrainCells;
extern u8 *gTerrainTiles;
extern s16 **gTerrainSubtiles;
extern s16 *gTerrainSamples;
extern s16 *gTerrainBias;

int sampleTerrainHeight(Position *pos) {
    /* FAKE(asm): preserve the two coordinate registers and the nested tile indices */
    register int x __asm__("$5");
    register int z __asm__("$4");
    register int cell __asm__("$10");
    register int row __asm__("$8");
    register int tile __asm__("$9");
    register int tileRow __asm__("$3");
    register int sub __asm__("$7");
    register int sample __asm__("$6");
    register int tmp __asm__("$2");
    x = pos->x;
    tmp = 0x80000;
    if (x < 0) x += 4095;
    x >>= 12;
    z = pos->z;
    x += tmp;
    if (z < 0) z += 4095;
    z >>= 12;
    z += 0x80000;
    cell = x;
    if (cell < 0) cell += 32767;
    cell >>= 15;
    cell &= 31;
    row = z;
    if (row < 0) row += 32767;
    row >>= 15;
    row &= 31;
    tile = x;
    if (tile < 0) tile += 4095;
    tile >>= 12;
    tile &= 7;
    tileRow = z;
    if (tileRow < 0) tileRow += 4095;
    tileRow >>= 12;
    tileRow &= 7;
    sub = x;
    if (sub < 0) sub += 511;
    sub >>= 9;
    sub &= 7;
    tmp = z;
    if (z < 0) tmp = z + 63;
    tmp >>= 6;
    tmp &= 56;
    sub += tmp;
    sample = x;
    if (sample < 0) sample += 127;
    sample >>= 7;
    sample &= 3;
    tmp = z;
    if (tmp < 0) tmp += 31;
    tmp >>= 5;
    tmp &= 12;
    sample += tmp;
    tmp = row ^ 31;
    tmp <<= 5;
    cell += tmp;
    tmp = tileRow ^ 7;
    tmp <<= 3;
    tile += tmp;
    __asm__(""); /* FAKE(asm): preserve table load order */
    tileRow = gTerrainCells[cell];
    tmp = (long)gTerrainTiles;
    tileRow <<= 6;
    tmp += tile;
    tileRow += tmp;
    __asm__("" : "=r"(tileRow) : "0"(tileRow)); /* FAKE(asm): reuse row for the lookup address */
    x = *(u8 *)(long)tileRow;
    if (x == 0) tmp = 1;
    else {
        tmp = x << 2;
        tileRow = (long)gTerrainSubtiles;
        tmp += tileRow;
        tileRow = *(int *)(long)tmp;
        tmp = sub << 1;
        tmp += tileRow;
        tmp = *(s16 *)(long)tmp;
        x = gTerrainSamples[tmp * 16 + sample];
        __asm__("" : : : "memory"); /* FAKE(asm): reload the tile map for the elevation bias */
        tileRow = gTerrainCells[cell];
        __asm__(""); /* FAKE(asm): preserve table load order */
        z = (long)gTerrainBias;
        tmp = tile << 1;
        tmp += z;
        tileRow <<= 7;
        tileRow += tmp;
        __asm__("" : "=r"(tileRow) : "0"(tileRow)); /* FAKE(asm): reuse row for the lookup address */
        tmp = *(s16 *)(long)tileRow;
        tmp = x - tmp;
    }
    return tmp;
}
