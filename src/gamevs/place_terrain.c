#include "types.h"

typedef struct { int x, y, z, fieldC, speed, pitch, yaw; } TerrainView;
extern TerrainView gTerrainView;
extern int gTerrainAltitude, gTerrainCount, gTerrainLimit;
extern s8 gTerrainOffsets[];
extern u8 *gTerrainCells, *gTerrainTiles;
extern s16 *gTerrainBias;
extern char gGridTransforms[];
extern int *gGridModels, *gFarGridModels;

#define FIELD(idx, pos) (*(int *)(gGridTransforms + (idx) + (pos)))

void placeTerrain(int player) {
    volatile int viewX, viewY, viewZ;
    volatile int pad; /* FAKE(pad): retain stack spacing */
    /* FAKE(asm): preserve the original register allocation */
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");
    register int b __asm__("$5");
    register int c __asm__("$6");
    register int tr __asm__("$7");
    register int model __asm__("$8");
    register int dz __asm__("$9");
    register int i __asm__("$10");
    register int z __asm__("$11");
    register int x __asm__("$12");
    register int dx __asm__("$13");
    register int cellZ __asm__("$14");
    register int cellX __asm__("$15");
    register int tileZ __asm__("$16");
    register int tileX __asm__("$17");
    register int total __asm__("$18");
    register int nearLimit __asm__("$19");
    register int midLimit __asm__("$20");
    register int closeLimit __asm__("$21");
    register int swap __asm__("$22");
    register int direction __asm__("$24");
    register int sign __asm__("$25");

    value = (player << 3) - player;
    temp = ((value << 3) - value) << 2;
    value = (int)&gTerrainView;
    b = temp + value;
    temp = ((TerrainView *)b)->pitch;
    value = (unsigned)(temp - 0x5A000) >= 0xB4000;
    temp = 360;
    if (!value) {
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        value = ((TerrainView *)b)->yaw / temp;
        a = value + 2176;
        a &= 4095;
        temp = 360;
        if (a < 0) a += 255;
        __asm__("" : "=r"(temp) : "0"(temp) : "memory"); /* FAKE(asm): reload object fields */
        value = ((TerrainView *)b)->pitch / temp;
        temp = value - 1024;
        temp &= 4095;
        a >>= 8;
        if (temp < 0) temp += 7;
        temp >>= 3;
        temp ^= 255;
    } else {
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        value = ((TerrainView *)b)->yaw / temp;
        a = value + 128;
        a &= 4095;
        temp = 360;
        if (a < 0) a += 255;
        __asm__("" : "=r"(temp) : "0"(temp) : "memory"); /* FAKE(asm): reload object fields */
        value = ((TerrainView *)b)->pitch / temp;
        temp = value + 1024;
        temp &= 4095;
        a >>= 8;
        if (temp < 0) temp += 7;
        temp >>= 3;
    }
    sign = 1;
    if (a & 8) sign = -1;
    swap = 1;
    if (a & 4) swap = -1;
    value = temp < 41;
    direction = 4;
    if (!value) direction = a & 3;
    value = gTerrainAltitude;
    temp = 0x300000;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    value /= temp;
    nearLimit = value + 16;
    value = -0x800000;
    if (nearLimit < 0) nearLimit = 0;
    temp = gTerrainAltitude;
    closeLimit = 4;
    if (value < temp) {
        midLimit = nearLimit + 6;
    } else {
        closeLimit = 0;
        midLimit = nearLimit + 16;
    }
    x = ((TerrainView *)b)->x;
    value = 0x80000;
    if (x < 0) x += 4095;
    x >>= 12;
    z = ((TerrainView *)b)->z;
    x += value;
    if (z < 0) z += 4095;
    z >>= 12;
    z += 0x80000;
    cellX = x;
    if (x < 0) cellX = x + 32767;
    cellX >>= 15;
    cellX &= 31;
    cellZ = z;
    if (z < 0) cellZ = z + 32767;
    cellZ >>= 15;
    cellZ &= 31;
    tileX = x;
    if (x < 0) tileX = x + 4095;
    tileX >>= 12;
    tileX &= 7;
    tileZ = z;
    if (z < 0) tileZ = z + 4095;
    temp = 0xFF000;
    x &= temp;
    value = -0x80000;
    x += value;
    z &= temp;
    z += value;
    value = ((TerrainView *)b)->x;
    tileZ >>= 12;
    tileZ &= 7;
    if (value < 0) value += 4095;
    viewX = value >> 12;
    value = ((TerrainView *)b)->y;
    if (value < 0) value += 4095;
    viewY = value >> 12;
    temp = ((TerrainView *)b)->z;
    total = 0;
    if (temp < 0) temp += 4095;
    viewZ = temp >> 12;
    gTerrainCount = 0;
    gTerrainLimit = 170;
    i = 0;
    do {
        __asm__(""); /* FAKE(asm): preserve load and argument order */
        if (swap == 1) {
            a = i << 1;
            value = (direction << 3) - direction;
            temp = value << 4;
            value += temp;
            value <<= 2;
            a += value;
            value = gTerrainOffsets[a];
            dx = value * sign;
            __asm__("nop"); /* FAKE(asm): retain padding after mflo */
            value = gTerrainOffsets[a + 1];
            dz = value * sign;
            __asm__("nop"); /* FAKE(asm): retain padding after mflo */
            c = tileX + dx;
        } else {
            a = i << 1;
            value = (direction << 3) - direction;
            temp = value << 4;
            value += temp;
            value <<= 2;
            a += value;
            value = gTerrainOffsets[a + 1];
            dx = value * sign;
            __asm__("nop"); /* FAKE(asm): retain padding after mflo */
            dz = gTerrainOffsets[a];
            value = -sign;
            dz *= value;
            __asm__("nop" : "=r"(dx) : "0"(dx)); /* FAKE(asm): retain padding after mflo */
            c = tileX + dx;
        }
        if (c < 0) {
            value = (c + 1) / 8 - 1;
            b = cellX + value;
            c &= 7;
        } else {
            b = cellX;
            if (c >= 8) {
                value = c;
                if (c < 0) value = c + 7;
                value >>= 3;
                b = cellX + value;
                value = c;
                if (c < 0) value = c + 7;
                value >>= 3;
                value <<= 3;
                c -= value;
            }
        }
        if (b >= 32) b = 31;
        else if (b < 0) b = 0;
        temp = tileZ + dz;
        if (temp < 0) {
            value = (temp + 1) / 8 - 1;
            a = cellZ + value;
            temp &= 7;
        } else {
            a = cellZ;
            if (temp >= 8) {
                value = temp;
                if (temp < 0) value = temp + 7;
                value >>= 3;
                a = cellZ + value;
                value = temp;
                if (temp < 0) value = temp + 7;
                value >>= 3;
                value <<= 3;
                temp -= value;
            }
        }
        if (a >= 32) a = 31;
        else if (a < 0) a = 0;
        value = (a ^ 31) << 5;
        b += value;
        value = (temp ^ 7) << 3;
        c += value;
        value = (int)gTerrainCells;
        b = value + b;
        __asm__("" : "=r"(b) : "0"(b)); /* FAKE(asm): preserve load and argument order */
        temp = *(u8 *)b;
        value = (int)gTerrainTiles;
        temp <<= 6;
        value += c;
        temp += value;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        model = *(u8 *)temp;
        if (model) {
            value = gTerrainCount;
            temp = (value << 3) - value;
            value = (temp << 3) - temp;
            tr = value << 2;
            value = viewX;
            temp = dx << 12;
            temp = x + temp;
            value -= 2048;
            temp -= value;
            FIELD(tr, 0x7C) = temp;
            value = viewZ;
            temp = dz << 12;
            temp = z + temp;
            value -= 2048;
            temp -= value;
            FIELD(tr, 0x84) = temp;
            temp = *(u8 *)b;
            value = c << 1;
            b = (int)gTerrainBias;
            a = viewY;
            temp <<= 7;
            value += b;
            temp += value;
            __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
            value = *(s16 *)temp;
            a = -a;
            a -= value;
            FIELD(tr, 0x80) = a;
            if (i < nearLimit) {
                value = model << 2;
                temp = (int)gGridModels;
                value += temp;
                value = *(int *)value;
                b = value + 12;
                if (i < closeLimit) FIELD(tr, 0xB4) = 640;
                else goto farTile; /* FAKE(goto): retain the shared branch target */
            } else {
                value = model << 2;
                temp = (int)gFarGridModels;
                value += temp;
                value = *(int *)value;
                b = value + 12;
                if (i < midLimit) {
                    temp = gTerrainCount;
                    value = (temp << 3) - temp;
                    temp = ((value << 3) - value) << 2;
                    FIELD(temp, 0xB4) = 640;
                } else {
farTile:
                    value = gTerrainCount;
                    temp = (value << 3) - value;
                    value = ((temp << 3) - temp) << 2;
                    FIELD(value, 0xB4) = 0;
                }
            }
            a = gTerrainCount;
            temp = (a << 3) - a;
            value = ((temp << 3) - temp) << 2;
            FIELD(value, 0xBC) = b;
            value = *(int *)(b + 20);
            a++;
            gTerrainCount = a;
            total += value;
        }
        if (total > 1100) break;
        i++;
    } while (i < gTerrainLimit);
}
