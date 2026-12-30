#include "types.h"

extern int gObjectCoordinates[];
extern int gViewMode, gWingmanEnabled, gAimTable, gSceneTable, gGridTileCount;
extern int gTerrainView[], gRangeOrigin[], gObjects[], gObjectTransforms[];
extern int gVelocityMatrix[], gDropMatrix[], gGridCoordinates[], gGridTileFlags[];
extern int gInputDepths[], gViewRotation[], gSmallObjects[], gMissileTransforms[];
extern int gMissileCoordinates[], gGridTransforms[];
extern void buildObjectRotation(int, int), TransMatrix(int, int);
extern void gsGetWorldTransform(int, int), gsGetScreenTransform(int, int);
extern void gsSetTransform(int), gsTransformLight(int), GsSortObject4(int, int, int, int);
extern void getBearing(int, int, int *);
extern int linkPlayerModel(int, int), linkMissionModel(int), linkMissileModel(int);

#define SCRATCH 0x1f800000
#define FIELD(base, idx, off) (*(int *)((int)(base) + (idx) + (off)))

void drawFlightModels(void) {
    /* FAKE(asm): preserve the original register allocation */
    register int p __asm__("$16");
    register int q __asm__("$17");
    register int i __asm__("$18");
    register int r __asm__("$19");
    register int trans __asm__("$20");
    register int rot __asm__("$21");
    register int view __asm__("$22");
    register int objects __asm__("$23");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");
    register int b __asm__("$5");
    register int c __asm__("$6");
    register int base __asm__("$8");
    int draw;
    int angles[4];

    q = (int)gRangeOrigin - 32;
    __asm__("" : "=r"(q) : "0"(q)); /* FAKE(asm): preserve load and argument order */
    value = *(int *)q;
    rot = SCRATCH;
    trans = SCRATCH + 16;
    if (value && gViewMode >= 2) {
        temp = 360;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        *(s16 *)rot = *(int *)(q + 52) / temp;
        *(s16 *)(SCRATCH + 2) = *(int *)(q + 56) / temp;
        value = *(int *)(q + 60) / temp;
        a = (int)gTerrainView;
        __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
        *(s16 *)(SCRATCH + 4) = value;
        value = *(int *)(q + 32);
        temp = *(int *)a;
        *(int *)trans = (value - temp) >> 12;
        value = *(int *)(q + 36);
        temp = *(int *)(a + 4);
        *(int *)(SCRATCH + 20) = (value - temp) >> 12;
        temp = *(int *)(a + 8);
        value = *(int *)(q + 40);
        b = q + 136;
        __asm__("" : : "r"(b)); /* FAKE(asm): preserve load and argument order */
        *(int *)(SCRATCH + 24) = (value - temp) >> 12;
        buildObjectRotation(SCRATCH, b);
        __asm__("" : "=r"(q) : "0"(q)); /* FAKE(asm): preserve load and argument order */
        TransMatrix(q + 136, SCRATCH + 16);
        value = linkPlayerModel(q - 40, 0);
        temp = 3;
        p = q + 132;
        if (value != temp) {
            *(int *)(q + 132) = 0;
            gsGetWorldTransform(p, SCRATCH);
            gsTransformLight(SCRATCH);
            gsGetScreenTransform(p, SCRATCH);
            gsSetTransform(SCRATCH);
            a = q + 212;
            GsSortObject4(a, gAimTable, 3, SCRATCH);
        }
    }
    __asm__("" : "=r"(rot), "=r"(trans) : "0"(rot), "1"(trans)); /* FAKE(asm): preserve load and argument order */
    gsTransformLight((int)gDropMatrix);
    if (gWingmanEnabled) {
        p = (int)gObjects + 40;
        __asm__("" : "=r"(p) : "0"(p)); /* FAKE(asm): preserve load and argument order */
        if (*(int *)p && gInputDepths[5] && linkPlayerModel(p - 40, 1) != 3) {
            temp = 360;
            __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
            *(s16 *)rot = *(int *)(p + 52) / temp;
            *(s16 *)(rot + 2) = *(int *)(p + 56) / temp;
            value = *(int *)(p + 60) / temp;
            a = (int)gTerrainView;
            __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
            *(s16 *)(rot + 4) = value;
            value = *(int *)(p + 32);
            temp = *(int *)a;
            *(int *)trans = (value - temp) >> 12;
            value = *(int *)(p + 36);
            temp = *(int *)(a + 4);
            *(int *)(trans + 4) = (value - temp) >> 12;
            temp = *(int *)(a + 8);
            value = *(int *)(p + 40);
            b = p + 136;
            a = rot;
            __asm__("" : : "r"(a), "r"(b)); /* FAKE(asm): preserve load and argument order */
            *(int *)(trans + 8) = (value - temp) >> 12;
            buildObjectRotation(a, b);
            __asm__("" : "=r"(p) : "0"(p)); /* FAKE(asm): preserve load and argument order */
            TransMatrix(p + 136, trans);
            gsGetScreenTransform(p + 132, SCRATCH);
            gsSetTransform(SCRATCH);
            a = p + 212;
            GsSortObject4(a, gAimTable, 3, SCRATCH);
        }
        angles[0] = 1;
    } else angles[0] = 0;
    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
    i = angles[0];
    if (i < 63) {
        value = i << 1;
        objects = (int)gObjects;
        r = 360;
        view = (int)gTerrainView;
        draw = (int)gObjectCoordinates + 80;
        __asm__("" : "=r"(objects), "=r"(r), "=r"(view), "=r"(draw) : "0"(objects), "1"(r), "2"(view), "3"(draw)); /* FAKE(asm): preserve load and argument order */
        do {
            value += i;
            value = (value << 2) + i;
            value = (value << 3) - i;
            q = value << 2;
            if (!FIELD(gObjects, q, 40)) goto resume; /* FAKE(goto): preserve the shared control path */
            value = i + 1;
            temp = ((value << 1) + value) << 2;
            if (!FIELD(gInputDepths, temp, 8)) goto resume; /* FAKE(goto): preserve the shared control path */
            value = linkMissionModel(q + objects);
            temp = 3;
            p = objects + 176;
            if (value == temp) goto resume; /* FAKE(goto): preserve the shared control path */
            *(s16 *)rot = FIELD(gObjects, q, 92) / r;
            *(s16 *)(rot + 2) = FIELD(gObjects, q, 96) / r;
            *(s16 *)(rot + 4) = FIELD(gObjects, q, 100) / r;
            value = FIELD(gObjectTransforms, q, 0);
            temp = *(int *)view;
            *(int *)trans = (value - temp) >> 12;
            value = FIELD(gObjectTransforms, q, 4);
            temp = *(int *)(view + 4);
            p = q + p;
            *(int *)(trans + 4) = (value - temp) >> 12;
            value = FIELD(gObjectTransforms, q, 8);
            temp = *(int *)(view + 8);
            a = rot;
            b = p;
            __asm__("" : : "r"(a), "r"(b)); /* FAKE(asm): preserve load and argument order */
            *(int *)(trans + 8) = (value - temp) >> 12;
            buildObjectRotation(a, b);
            TransMatrix(p, trans);
            a = objects + 172;
            a = q + a;
            gsGetScreenTransform(a, SCRATCH);
            gsSetTransform(SCRATCH);
            a = q + draw;
            GsSortObject4(a, gAimTable, 3, SCRATCH);
resume:
            i++;
            if (i >= 63) break;
            value = i << 1;
        } while (1);
    }

    a = (int)gGridCoordinates;
    b = (int)gVelocityMatrix;
    i = 0;
    gsGetWorldTransform(a, b);
    __asm__("" : "=r"(i) : "0"(i)); /* FAKE(asm): preserve load and argument order */
    gsTransformLight((int)gVelocityMatrix);
    value = gGridTileCount;
    temp = i << 3;
    if (value > 0) {
        r = (int)gGridCoordinates;
        q = (int)gGridTransforms + 180;
        __asm__("" : "=r"(r), "=r"(q) : "0"(r), "1"(q)); /* FAKE(asm): preserve load and argument order */
        do {
            temp -= i;
            value = (temp << 3) - temp;
            p = value << 2;
            gsGetScreenTransform(p + r, SCRATCH);
            gsSetTransform(SCRATCH);
            value = i << 2;
            if (FIELD(gGridTileFlags, value, 0)) {
                a = p + q;
                b = gAimTable;
                c = 3;
            } else {
                value = (i << 3) - i;
                a = (value << 3) - value;
                a <<= 2;
                a += q;
                b = gSceneTable;
                c = 12;
            }
            GsSortObject4(a, b, c, SCRATCH);
            value = gGridTileCount;
            i++;
            temp = i << 3;
        } while (i < value);
    }

    i = 0;
    draw = (int)gMissileTransforms;
    r = (int)gTerrainView;
    view = (int)gMissileCoordinates + 4;
    objects = (int)gSmallObjects + 252;
    __asm__("" : "=r"(draw), "=r"(r), "=r"(view), "=r"(objects) : "0"(draw), "1"(r), "2"(view), "3"(objects)); /* FAKE(asm): preserve load and argument order */
    do {
        value = (i << 3) + i;
        value = (value << 2) + i;
        p = value << 3;
        if (!FIELD(gSmallObjects, p, 48) || !FIELD(gSmallObjects, p, 40)) continue;
        base = (int)gSmallObjects;
        __asm__("" : "=r"(base) : "0"(base)); /* FAKE(asm): preserve load and argument order */
        if (!linkMissileModel(p + base)) continue;
        value = 1;
        temp = FIELD(gSmallObjects, p, 48);
        if (temp == value) {
            a = p + draw;
            getBearing(a, (int)gTerrainView, angles);
            value = gViewRotation[0];
            a = -0x5a000;
            temp = 0xb3fff;
            value += a;
            if ((unsigned)value <= (unsigned)temp &&
                (unsigned)(FIELD(gSmallObjects, p, 92) + a) <= (unsigned)temp) {
                __asm__("" : : "r"(temp)); /* FAKE(asm): preserve load and argument order */
                value = angles[0];
                temp = (value << 1) + value;
                value = (temp << 4) - temp;
                value <<= 3;
                FIELD(gSmallObjects, p, 100) = value + 0x10e000;
            } else {
                a = (i << 3) + i;
                a <<= 2;
                value = angles[0];
                a += i;
                a <<= 3;
                temp = (value << 1) + value;
                value = (temp << 4) - temp;
                value <<= 3;
                FIELD(gSmallObjects, a, 100) = value + 0x5a000;
            }
        }
        p = (i << 3) + i;
        p = (p << 2) + i;
        p <<= 3;
        value = FIELD(gSmallObjects, p, 92);
        temp = 360;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        *(s16 *)rot = value / temp;
        *(s16 *)(rot + 2) = FIELD(gSmallObjects, p, 96) / temp;
        *(s16 *)(rot + 4) = FIELD(gSmallObjects, p, 100) / temp;
        value = FIELD(gMissileTransforms, p, 0);
        temp = *(int *)r;
        *(int *)trans = (value - temp) >> 12;
        value = FIELD(gMissileTransforms, p, 4);
        temp = *(int *)(r + 4);
        q = p + view;
        *(int *)(trans + 4) = (value - temp) >> 12;
        value = FIELD(gMissileTransforms, p, 8);
        temp = *(int *)(r + 8);
        b = q;
        a = rot;
        __asm__("" : : "r"(b), "r"(a)); /* FAKE(asm): preserve load and argument order */
        *(int *)(trans + 8) = (value - temp) >> 12;
        buildObjectRotation(a, b);
        TransMatrix(q, trans);
        FIELD(gMissileCoordinates, p, 0) = 0;
        a = view - 4;
        gsGetScreenTransform(p + a, SCRATCH);
        gsSetTransform(SCRATCH);
        a = p + objects;
        GsSortObject4(a, gAimTable, 3, SCRATCH);
    } while (++i < 32);
}
