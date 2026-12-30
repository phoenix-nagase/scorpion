#include "types.h"

extern int gTerrainView[], gHorizonAltitude, gTextTableIndex;
extern int gViewRotation, gHorizonRoll, gVelocityMatrix[], gDropMatrix[];

extern u8 gEffects[], gWorldSprites[], gLightSprites[], gWorldLight[];
extern u16 D_8009DB8C, D_8009DB98;
extern int gCampaignStage, gAimTable;
void buildObjectRotation(void *, void *);
void gsTransposeMatrix(void *, void *);
void gsLoadRotation(void *);
void SetTransMatrix(void *);
void applyAtlasFrame(void *);
int gsLengthRoot(int);
int projectFlightPoint(void *, void *);
void gsSortRotatedSprite(int, int, int);

#define FIELD(name, off) (*(int *)((u8 *)(name) + (off)))
#define EFFECT(field) FIELD(gEffects, a + (field))
#define SHORT(name, off) (*(s16 *)((u8 *)(name) + (off)))
#define HALF(name, off) (*(u16 *)((u8 *)(name) + (off)))

void drawWorldSprites(void) {
    int rotation[8];
    int pad[4]; /* FAKE(pad): reserve local space */
    /* FAKE(asm): scratchpad buffers and pointers across projection calls */
    register s16 *point __asm__("$19");
    register int *delta __asm__("$20");
    register int *angles __asm__("$17");
    register int *eye __asm__("$22");
    register int scale __asm__("$21");
    register int *sprites __asm__("$20");
    register int farPlane;
    register int screen;
    register int off __asm__("$16"); /* FAKE(asm): preserve register allocation */
    register int i __asm__("$17"); /* FAKE(asm): preserve register allocation */
    register int angle __asm__("$18"); /* FAKE(asm): preserve register allocation */
    register int page __asm__("$23");
    register int origin __asm__("$21");
    register int coords __asm__("$8");
    register int v __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int u __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register int a __asm__("$4"); /* FAKE(asm): preserve register allocation */
    register int b __asm__("$5"); /* FAKE(asm): preserve register allocation */
    register int c __asm__("$6"); /* FAKE(asm): preserve register allocation */
    register int depth __asm__("$7"); /* FAKE(asm): preserve register allocation */

    v = gTextTableIndex;
    angles = &gViewRotation;
    __asm__("" : "=r"(angles) : "0"(angles)); /* FAKE(asm): keep rotation base */
    page = v ? 240 : 0;
    v = angles[0];
    off = 360;
    __asm__("" : "=r"(off) : "0"(off)); /* FAKE(asm): keep divisor */
    v /= off;
    point = (s16 *)0x1f800000;
    point[0] = v;
    *(s16 *)0x1f800002 = angles[1] / off;
    v = angles[2] / off;
    a = 0x1f800000;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): hold address */
    *(s16 *)0x1f800004 = v;
    buildObjectRotation((void *)a, rotation);
    gsTransposeMatrix(rotation, gVelocityMatrix);
    gsLoadRotation(gVelocityMatrix);
    SetTransMatrix(gDropMatrix);
    delta = (int *)0x1f800010;
    u = gViewRotation;
    u -= 0x5A000;
    v = 0xB3FFF;
    if ((unsigned)u <= (unsigned)v) {
        v = angles[2] / off;
        angle = v + 2048;
        angle ^= 4095;
    } else {
        v = gHorizonRoll;
        u = 360;
        __asm__("" : "=r"(u) : "0"(u)); /* FAKE(asm): keep divisor */
        angle = (v / u) ^ 4095;
    }
    u = angle * 3;
    v = u * 15;
    angle = v << 3;
    i = 0;
    eye = gTerrainView;
    origin = (int)gEffects;
    farPlane = 32767;
    __asm__("" : : "r"(eye), "r"(origin), "r"(farPlane)); /* FAKE(asm): keep loop bases */
    for (; i < 96; i++) {
        v = i * 41;
        a = v << 2;
        if (!EFFECT(48) || !EFFECT(40))
            continue;
        v = EFFECT(108);
        u = eye[0];
        v = (v - u) >> 12;
        delta[0] = v;
        point[0] = v;
        v = EFFECT(112);
        u = eye[1];
        v = (v - u) >> 12;
        delta[1] = v;
        point[1] = v;
        v = EFFECT(116);
        u = eye[2];
        v = (v - u) >> 12;
        delta[2] = v;
        point[2] = v;
        u = EFFECT(40);
        v = EFFECT(44);
        if (u != v)
            applyAtlasFrame((void *)(a + origin));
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
        if (gsLengthRoot(a + u) > farPlane || !(v = off & 1))
            continue;
        v = i * 41;
        off = v << 2;
        a = (int)point;
        coords = (int)gEffects + 76;
        depth = projectFlightPoint((void *)a, (void *)(off + coords));
        if (depth > farPlane || depth < 129)
            continue;
        a = off + origin;
        v = HALF(gEffects, off + 78);
        u = FIELD(gEffects, off + 152);
        HALF(gEffects, off + 78) = v + page;
        v = u * 384 / depth;
        u = FIELD(gEffects, off + 156);
        HALF(gEffects, off + 100) = v;
        v = u * 384 / depth;
        u = D_8009DB8C;
        HALF(gEffects, off + 102) = v;
        v = HALF(gEffects, off + 76);
        v -= u;
        *(s16 *)(a + 76) = v;
        __asm__ volatile("" : "=r"(origin) : "0"(origin)); /* FAKE(asm): preserve load and argument order */
        v = (s16)v;
        if (__builtin_abs(v) >= 170) continue;

        v = off + origin;
        u = HALF(gEffects, off + 78);
        a = D_8009DB98;
        u -= a;
        *(s16 *)(v + 78) = u;
        u = (s16)u;
        if (__builtin_abs(u) >= 130) continue;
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
        gsSortRotatedSprite(a, gAimTable, c >> 5);
        gsLoadRotation(gVelocityMatrix);
        SetTransMatrix(gDropMatrix);
    }
    __asm__ volatile("" : : : "$2"); /* FAKE(asm): preserve load and argument order */
    v = -10240;
    i = 0;
    eye = gTerrainView;
    scale = -32768;
    u = gHorizonAltitude;
    screen = (int)gWorldSprites + 4;
    __asm__("" : "=r"(screen) : "0"(screen)); /* FAKE(asm): hold address */
    sprites = (int *)gWorldSprites;
    u >>= 12;
    point[1] = v - u;
    for (; i < 16; i++) {
        u = i & 12;
        v = eye[0];
        u <<= 12;
        a = (int)point;
        v >>= 12;
        v &= 16383;
        v += scale;
        point[0] = (u -= v);
        v = eye[2];
        u = i & 3;
        u <<= 14;
        v >>= 12;
        v &= 16383;
        v += scale;
        point[2] = (u -= v);
        v = i * 9;
        off = v << 2;
        depth = projectFlightPoint((void *)a, (void *)(off + screen));
        v = 32767;
        if (v < depth || depth < 1536)
            continue;
        a = off + (int)sprites;
        v = HALF(gWorldSprites, off + 6);
        u = D_8009DB8C;
        HALF(gWorldSprites, off + 6) = v + page;
        v = HALF(gWorldSprites, off + 4);
        v -= u;
        *(s16 *)(a + 4) = v;
        v = (s16)v;
        if (__builtin_abs(v) >= 160)
            continue;
        v = HALF(gWorldSprites, off + 6);
        u = D_8009DB98;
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
        a = u + (int)sprites;
        if (v < 0) v += 31;
        gsSortRotatedSprite(a, gAimTable, v >> 5);
        gsLoadRotation(gVelocityMatrix);
        SetTransMatrix(gDropMatrix);
    }
    point[2] = 0;
    point[0] = 0;
    point[1] = -32767;
    if (projectFlightPoint(point, gWorldLight + 4) <= 0)
        return;
    a = (int)gWorldLight + 6;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    v = *(u16 *)a;
    u = D_8009DB98;
    v += page;
    *(s16 *)a = v;
    b = v - u;
    v = *(u16 *)(a - 2);
    u = D_8009DB8C;
    *(s16 *)a = b;
    v -= u;
    *(s16 *)(a - 2) = v;
    v = (s16)v;
    c = a - 2;
    if (__builtin_abs(v) < 170 && ({ __asm__("" : "=r"(c) : "0"(c)); 1; }) && __builtin_abs((v = (s16)b)) < 130) { /* FAKE(asm): preserve load and argument order */
        a = c - 4;
        *(int *)(c + 28) = angle;
        gsSortRotatedSprite(a, gAimTable, 512);
    }
    if (gCampaignStage == 3 || i <= 0)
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
