#include "types.h"

extern int gTerrainView[], gTerrainViewY[], gTerrainViewZ[], gTextTableIndex;
extern int gTerrainPitch[], gTerrainYaw[], gTerrainRoll[], gVelocityMatrix[], gDropMatrix[];
extern u8 gEffectScreenXY[], gWorldSpriteXY[];
extern u8 gEffects[], gWorldSprites[], gLightSprites[], gWorldLight[];
extern u16 gVsCenterX, gVsScale;
extern int gVsMissionIndex, gAimTable;
void buildObjectRotation(void *, void *);
void gsTransposeMatrix(void *, void *);
void gsLoadRotation(void *);
void SetTransMatrix(void *);
void applyAtlasFrame(void *);
int gsLengthRoot(int);
int projectFlightPoint(void *, void *);
void gsSortRotatedSprite(int, int, int);

#define FIELD(name, off) (*(int *)((u8 *)(name) + (off)))
#define EFFECT(field) FIELD(gEffects, b + (field))
#define SHORT(name, off) (*(s16 *)((u8 *)(name) + (off)))
#define HALF(name, off) (*(u16 *)((u8 *)(name) + (off)))

void drawWorldSprites(int ot, int player) {
    int delta[4];
    s16 point[4];
    int rotation[8];
    int pad[4]; /* FAKE(pad): preserve the original local frame. */
    register int off __asm__("$16"); /* FAKE(asm): preserve register allocation */
    register int i __asm__("$17"); /* FAKE(asm): preserve register allocation */
    register int angle __asm__("$18"); /* FAKE(asm): preserve register allocation */
    register int p __asm__("$19") = player; /* FAKE(asm): preserve register allocation */
    register int origin __asm__("$20"); /* FAKE(asm): preserve register allocation */
    register int limit __asm__("$21"); /* FAKE(asm): preserve register allocation */
    register int page __asm__("$22"); /* FAKE(asm): preserve register allocation */
    register int order __asm__("$23"); /* FAKE(asm): preserve register allocation */
    int coords;
    register int v __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int u __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register int a __asm__("$4"); /* FAKE(asm): preserve register allocation */
    register int b __asm__("$5"); /* FAKE(asm): preserve register allocation */
    register int c __asm__("$6"); /* FAKE(asm): preserve register allocation */
    register int depth __asm__("$7"); /* FAKE(asm): preserve register allocation */

    __asm__("" : "=r"(p) : "0"(p)); /* FAKE(asm): preserve load and argument order */
    v = gTextTableIndex;
    u = p * 7;
    page = v ? 240 : 0;
    v = u * 7;
    angle = v << 2;
    v = FIELD(gTerrainPitch, angle);
    i = 360;
    __asm__("" : "=r"(i) : "0"(i)); /* FAKE(asm): preserve load and argument order */
    point[0] = v / i;
    point[1] = FIELD(gTerrainYaw, angle) / i;
    v = FIELD(gTerrainRoll, angle) / i;
    order = ot;
    off = (int)rotation;
    a = (int)point;
    b = off;
    __asm__("" : : "r"(a), "r"(b)); /* FAKE(asm): preserve load and argument order */
    point[2] = v;
    buildObjectRotation((void *)a, (void *)b);
    gsTransposeMatrix((void *)off, gVelocityMatrix);
    gsLoadRotation(gVelocityMatrix);
    SetTransMatrix(gDropMatrix);
    u = FIELD(gTerrainPitch, angle);
    u -= 0x5A000;
    v = 0xB3FFF;
    if ((unsigned)u <= (unsigned)v) {
        v = FIELD(gTerrainRoll, angle) / i;
        angle = v + 2048;
        angle ^= 4095;
    } else {
        u = p * 7;
        v = u * 28;
        v = FIELD(gTerrainRoll, v);
        u = 360;
        __asm__("" : "=r"(u) : "0"(u)); /* FAKE(asm): preserve load and argument order */
        angle = (v / u) ^ 4095;
    }
    u = angle * 3;
    v = u * 15;
    angle = v << 3;
    i = 0;
    origin = (int)gEffects;
    limit = 32767;
    coords = (int)gEffectScreenXY;
    __asm__("" : "=r"(origin), "=r"(limit), "=r"(coords) : "0"(origin), "1"(limit), "2"(coords)); /* FAKE(asm): preserve load and argument order */
    for (; i < 64; i++) {
        v = i * 41;
        b = v << 2;
        if (!EFFECT(48) || !EFFECT(40))
            continue;
        v = p * 7;
        a = v * 28;
        v = EFFECT(108);
        u = FIELD(gTerrainView, a);
        v = (v - u) >> 12;
        delta[0] = v;
        point[0] = v;
        v = EFFECT(112);
        u = FIELD(gTerrainViewY, a);
        v = (v - u) >> 12;
        delta[1] = v;
        point[1] = v;
        v = EFFECT(116);
        u = FIELD(gTerrainViewZ, a);
        v = (v - u) >> 12;
        delta[2] = v;
        point[2] = v;
        u = EFFECT(40);
        v = EFFECT(44);
        if (u != v)
            applyAtlasFrame((void *)(b + origin));
        a = delta[0];
        off = __builtin_abs(a);
        a *= a;
        __asm__("nop" : "=r"(a) : "0"(a)); /* FAKE(asm): retain padding after mflo */
        b = delta[1];
        v = __builtin_abs(b);
        b *= b;
        __asm__("nop" : "=r"(b) : "0"(b)); /* FAKE(asm): retain padding after mflo */
        u = delta[2];
        off += v;
        v = __builtin_abs(u);
        u *= u;
        __asm__("nop" : "=r"(u) : "0"(u)); /* FAKE(asm): retain padding after mflo */
        off += v;
        v = 0xAFFF;
        v = v < off;
        off = v ^ 1;
        a += b;
        if (gsLengthRoot(a + u) > limit || !(v = off & 1))
            continue;
        v = i * 41;
        off = v << 2;
        depth = projectFlightPoint(point, (void *)(off + coords));
        if (depth > limit || depth < 129)
            continue;
        a = off + origin;
        v = HALF(gEffects, off + 78);
        u = FIELD(gEffects, off + 152);
        HALF(gEffects, off + 78) = v + page;
        v = u * 384 / depth;
        u = FIELD(gEffects, off + 156);
        HALF(gEffects, off + 100) = v;
        v = u * 384 / depth;
        u = gVsCenterX;
        HALF(gEffects, off + 102) = v;
        v = HALF(gEffects, off + 76);
        v -= u;
        *(s16 *)(a + 76) = v;
        __asm__ volatile("" : "=r"(origin) : "0"(origin)); /* FAKE(asm): preserve load and argument order */
        v = (s16)v;
        if (__builtin_abs(v) >= 100) continue;

        v = off + origin;
        u = HALF(gEffects, off + 78);
        a = gVsScale;
        u -= a;
        *(s16 *)(v + 78) = u;
        u = (s16)u;
        if (__builtin_abs(u) >= 120) continue;
        if (SHORT(gEffects, off + 100) <= 0 || SHORT(gEffects, off + 102) <= 0)
            continue;
        c = depth;
        if (!FIELD(gEffects, off + 148))
            FIELD(gEffects, off + 104) = angle + 0xB4000;
        v = i * 164;
        u = (int)gEffects + 72;
        a = v + u;
        if (depth < 0)
            c = depth + 31;
        gsSortRotatedSprite(a, order, c >> 5);
        gsLoadRotation(gVelocityMatrix);
        SetTransMatrix(gDropMatrix);
    }
    __asm__ volatile("" : : : "$2"); /* FAKE(asm): preserve load and argument order */
    u = p * 7;
    v = u * 28;
    u = FIELD(gTerrainViewY, v);
    v = -10240;
    u /= 4096;
    point[1] = v - u;
    i = 0;
    v = p * 7;
    origin = v * 7;
    __asm__("" : "=r"(p) : "0"(p)); /* FAKE(asm): preserve load and argument order */
    v = p * 7;
    p = v * 7;
    coords = (int)gWorldSpriteXY;
    limit = (int)gWorldSprites;
    __asm__("" : "=r"(coords), "=r"(limit) : "0"(coords), "1"(limit)); /* FAKE(asm): preserve load and argument order */
    for (; i < 16; i++) {
        v = i & 12;
        a = v << 12;
        v = origin << 2;
        v = FIELD(gTerrainView, v);
        u = -32768;
        v /= 4096;
        v &= 16383;
        v += u;
        point[0] = a - v;
        v = i & 3;
        a = v << 14;
        v = p << 2;
        v = FIELD(gTerrainViewZ, v);
        u = -32768;
        v /= 4096;
        v &= 16383;
        v += u;
        point[2] = a - v;
        v = i * 9;
        off = v << 2;
        depth = projectFlightPoint(point, (void *)(off + coords));
        v = 32767;
        if (v < depth || depth < 1536)
            continue;
        a = off + limit;
        v = HALF(gWorldSprites, off + 6);
        u = gVsCenterX;
        HALF(gWorldSprites, off + 6) = v + page;
        v = HALF(gWorldSprites, off + 4);
        v -= u;
        *(s16 *)(a + 4) = v;
        v = (s16)v;
        if (__builtin_abs(v) >= 140)
            continue;
        v = HALF(gWorldSprites, off + 6);
        u = gVsScale;
        v -= u;
        *(s16 *)(a + 6) = v;
        v = (s16)v;
        if (__builtin_abs(v) >= 120)
            continue;
        b = off;
        FIELD(gWorldSprites, off + 32) = angle;
        u = a;
        __asm__("" : "=r"(u) : "0"(u)); /* FAKE(asm): preserve load and argument order */
        c = u;
        __asm__("" : : "r"(c)); /* FAKE(asm): preserve load and argument order */
        v = depth;
        if (depth < 0) v = depth + 511;
        v = (v >> 9) + 8;
        *(u8 *)(c + 22) = v;
        *(u8 *)(u + 21) = v;
        gWorldSprites[b + 20] = v;
        v = 0xC00000 / depth;
        u = i * 36;
        HALF(gWorldSprites, u + 28) = v;
        HALF(gWorldSprites, u + 30) = v;
        v = depth;
        a = u + limit;
        if (v < 0) v += 31;
        gsSortRotatedSprite(a, order, v >> 5);
        gsLoadRotation(gVelocityMatrix);
        SetTransMatrix(gDropMatrix);
    }
    point[2] = 0;
    point[0] = 0;
    point[1] = -256;
    if (projectFlightPoint(point, gWorldLight + 4) <= 0)
        return;
    a = (int)gWorldLight + 6;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    v = *(u16 *)a;
    u = gVsScale;
    v += page;
    *(s16 *)a = v;
    b = v - u;
    v = *(u16 *)(a - 2);
    u = gVsCenterX;
    *(s16 *)a = b;
    v -= u;
    *(s16 *)(a - 2) = v;
    v = (s16)v;
    c = a - 2;
    if (__builtin_abs(v) < 100 && ({ __asm__("" : "=r"(c) : "0"(c)); 1; }) && __builtin_abs((v = (s16)b)) < 130) { /* FAKE(asm): preserve load and argument order */
        a = c - 4;
        *(int *)(c + 28) = angle;
        gsSortRotatedSprite(a, order, 512);
    }
    if (gVsMissionIndex == 3 || i <= 0)
        return;
    u = (int)gWorldLight + 4;
    __asm__("" : "=r"(u) : "0"(u)); /* FAKE(asm): preserve load and argument order */
    if (__builtin_abs(*(s16 *)u) >= 768 || __builtin_abs(*(s16 *)(u + 2)) >= 768)
        return;
    i = 0;
    off = (int)gWorldLight + 4;
    for (; i < 8; ) {
        v = i * 9;
        c = v << 2;
        __asm__ volatile("" : "=r"(i) : "0"(i)); /* FAKE(asm): preserve load and argument order */
        u = i * 3;
        b = *(s16 *)off;
        u = (u << 7) + 1;
        v = (b << 8) / u;
        b -= v;
        SHORT(gLightSprites, c + 4) = b;
        a = *(s16 *)(off + 2);
        v = (a << 8) / u;
        a -= v;
        __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
        v = SHORT(gLightSprites, c + 4);
        SHORT(gLightSprites, c + 6) = a;
        i++;
        if (__builtin_abs(v) >= 170 || __builtin_abs((v = (s16)a)) >= 130)
            continue;
        a = (int)gLightSprites;
        b = gAimTable;
        gsSortRotatedSprite(c + a, b, 256);
    }
}
