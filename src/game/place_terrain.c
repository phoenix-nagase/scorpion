#include "types.h"

typedef struct { int x, y, z, fieldC, speed, pitch, yaw; } TerrainView;
extern TerrainView gTerrainView;
extern int gViewRotation, gViewYaw;
extern int gFlightRule, gGridTileFlags[], gGridModelFlags[];
extern int gTerrainHeightInput, gGridTileCount, gGridTileLimit;
extern s8 gGridOffsets[];
extern u8 *gTerrainCells, *gTerrainTiles;
extern s16 *gTerrainBias;
extern char gGridTransforms[];
extern int *gGridModels, *gFarGridModels;

#define FIELD(idx, pos) (*(int *)(gGridTransforms + (idx) + (pos)))

void placeTerrain(void) {
    volatile int viewX, viewY, viewZ; /* FAKE(volatile): preserve stack slots across the tile loop */
    volatile int bias, pad[2]; /* FAKE(volatile): keep bias on stack */ /* FAKE(pad): retain stack spacing */
    /* FAKE(asm): preserve the original register allocation */
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");
    register int c __asm__("$5");
    register int b __asm__("$6");
    register int model __asm__("$7");
    register int z __asm__("$8");
    register int x __asm__("$9");
    register int rank __asm__("$10");
    register int dx __asm__("$11");
    register int dz __asm__("$12");
    register int i __asm__("$13");
    register int cellZ __asm__("$14");
    register int cellX __asm__("$15");
    register int tileX __asm__("$16");
    register int direction __asm__("$17");
    register int nearLimit __asm__("$18");
    register int total __asm__("$19");
    register int midLimit __asm__("$20");
    register int closeLimit __asm__("$21");
    register int swap __asm__("$22");
    register int flags __asm__("$23");
    register int sign __asm__("$24");
    register int tileZ __asm__("$25");

    if (gFlightRule) {
        nearLimit = 2;
        closeLimit = 4;
        midLimit = 8;
        gGridTileLimit = 80;
        dx = -4;
        dz = 0;
    } else {
        value = gViewRotation;
        value -= 0x5A000;
        temp = 0xB3FFF;
        temp = (unsigned)value > (unsigned)temp;
        if (!temp) {
            temp = 360;
            __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
            value = gViewYaw / temp;
            a = value + 2176;
            a &= 4095;
            temp = 360;
            if (a < 0) a += 255;
            __asm__("" : "=r"(temp) : "0"(temp) : "memory"); /* FAKE(asm): reload object fields */
            value = gViewRotation / temp;
            value -= 1024;
            value &= 4095;
            a >>= 8;
            if (value < 0) value += 7;
            value >>= 3;
            value ^= 255;
        } else {
            temp = 360;
            __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
            value = gViewYaw / temp;
            a = value + 128;
            a &= 4095;
            temp = 360;
            if (a < 0) a += 255;
            __asm__("" : "=r"(temp) : "0"(temp) : "memory"); /* FAKE(asm): reload object fields */
            value = gViewRotation / temp;
            value += 1024;
            value &= 4095;
            a >>= 8;
            if (value < 0) value += 7;
            value >>= 3;
        }
        value = value < 41;
        direction = 4;
        if (!value) direction = a & 3;
        value = gTerrainHeightInput;
        temp = 0x300000;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        value /= temp;
        nearLimit = value + 16;
        value = -0x800000;
        if (nearLimit < 0) nearLimit = 0;
        temp = gTerrainHeightInput;
        closeLimit = 4;
        if (value < temp) {
            midLimit = nearLimit + 12;
        } else {
            closeLimit = 0;
            midLimit = nearLimit + 32;
        }
        temp = gTerrainHeightInput;
        value = 0x70000;
        if (temp < 0) {
            __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
            value |= 65535;
            temp += value;
        }
        temp >>= 19;
        value = 120;
        value -= temp;
        gGridTileLimit = value;
        __asm__(""); /* FAKE(asm): preserve load and argument order */
        sign = 1;
        if (value > 200) gGridTileLimit = 200;
        __asm__(""); /* FAKE(asm): preserve load and argument order */
        swap = 1;
        if (a & 8) sign = -1;
        __asm__(""); /* FAKE(asm): preserve load and argument order */
        value = a & 4;
        if (value) swap = -1;
    }
    x = gTerrainView.x;
    value = 0x80000;
    if (x < 0) x += 4095;
    x >>= 12;
    z = gTerrainView.z;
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
    value = gTerrainView.x;
    tileZ >>= 12;
    tileZ &= 7;
    if (value < 0) value += 4095;
    viewX = value >> 12;
    value = gTerrainView.y;
    if (value < 0) value += 4095;
    viewY = value >> 12;
    value = gTerrainView.z;
    total = 0;
    if (value < 0) value += 4095;
    viewZ = value >> 12;
    gGridTileCount = 0;
    __asm__(""); /* FAKE(asm): preserve load and argument order */

    i = 0;
    if (gGridTileLimit <= 0) return;
    flags = (int)gGridTileFlags;
    __asm__("" : "=r"(flags) : "0"(flags)); /* FAKE(asm): preserve load and argument order */
    do {
        if (gFlightRule) {
            if (++dx >= 4) {
                dx = -4;
                dz++;
            }
            rank = gGridTileCount;
            c = tileX + dx;
        } else {
            if (swap == 1) {
                a = i << 1;
                value = (direction << 3) - direction;
                temp = value << 4;
                value += temp;
                value <<= 2;
                a += value;
                value = gGridOffsets[a];
                dx = value * sign;
                __asm__("nop"); /* FAKE(asm): retain padding after mflo */
                value = gGridOffsets[a + 1];
                dz = value * sign;
                __asm__("nop"); /* FAKE(asm): retain padding after mflo */
                rank = i;
            } else {
                a = i << 1;
                value = (direction << 3) - direction;
                temp = value << 4;
                value += temp;
                value <<= 2;
                a += value;
                dx = gGridOffsets[a + 1];
                dx *= sign;
                __asm__("nop"); /* FAKE(asm): retain padding after mflo */
                dz = gGridOffsets[a];
                __asm__(""); /* FAKE(asm): preserve load and argument order */
                value = -sign;
                dz *= value;
                __asm__("nop"); /* FAKE(asm): retain padding after mflo */
                __asm__("" : "=r"(dx) : "0"(dx)); /* FAKE(asm): preserve load and argument order */
                rank = i;
            }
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
        value += b;
        b = *(u8 *)value;
        value = (int)gTerrainTiles;
        temp = b << 6;
        value += c;
        temp += value;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        model = *(u8 *)temp;
        if (model) {
            temp = b << 7;
            a = (int)gTerrainBias;
            value = c << 1;
            value += a;
            temp += value;
            __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
            value = *(s16 *)temp;
            bias = value;
            value = gGridTileCount;
            temp = (value << 3) - value;
            value = (temp << 3) - temp;
            a = value << 2;
            value = viewX;
            __asm__(""); /* FAKE(asm): preserve load and argument order */
            temp = dx << 12;
            temp = x + temp;
            value -= 2048;
            temp -= value;
            FIELD(a, 0x7C) = temp;
            value = viewZ;
            __asm__(""); /* FAKE(asm): preserve load and argument order */
            temp = dz << 12;
            temp = z + temp;
            value -= 2048;
            temp -= value;
            FIELD(a, 0x84) = temp;
            value = viewY;
            temp = bias;
            value = -value;
            value -= temp;
            FIELD(a, 0x80) = value;
            if (rank < nearLimit) {
                value = model << 2;
                temp = (int)gGridModels;
                value += temp;
                value = *(int *)value;
                c = value + 12;
                __asm__("" : "=r"(c) : "0"(c)); /* FAKE(asm): preserve load and argument order */
                value = rank < closeLimit;
                if (value) FIELD(a, 0xB4) = 640;
                else goto farTile; /* FAKE(goto): preserve the shared control path */
            } else {
                value = model << 2;
                temp = (int)gFarGridModels;
                value += temp;
                value = *(int *)value;
                c = value + 12;
                __asm__("" : "=r"(c) : "0"(c)); /* FAKE(asm): preserve load and argument order */
                value = rank < midLimit;
                if (value) {
                    temp = gGridTileCount;
                    value = (temp << 3) - temp;
                    temp = ((value << 3) - value) << 2;
                    FIELD(temp, 0xB4) = 640;
                } else {
farTile:
                    value = gGridTileCount;
                    temp = (value << 3) - value;
                    value = ((temp << 3) - temp) << 2;
                    FIELD(value, 0xB4) = 0;
                }
            }
            a = gGridTileCount;
            value = (a << 3) - a;
            temp = ((value << 3) - value) << 2;
            FIELD(temp, 0xBC) = c;
            value = bias;
            if (value) {
                value = a << 2;
                value += flags;
                temp = 1;
            } else {
                value = gGridTileCount;
                __asm__(""); /* FAKE(asm): preserve load and argument order */
                temp = model << 2;
                temp = *(int *)((char *)gGridModelFlags + temp);
                value <<= 2;
                value += flags;
            }
            *(int *)value = temp;
            value = *(int *)(c + 20);
            total += value;
            gGridTileCount++;
        }
        if (total > 1750) break;
        i++;
    } while (i < gGridTileLimit);
}
