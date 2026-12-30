#include "types.h"

extern int gTerrainView[], gViewMode, gPlayerFlightY, gPlayerFlightZ, gPlayerFlights[];
extern int gVelocityMatrix[], gDropMatrix[], gGridCoordinates[], gTerrainCount;
extern int gObjectCoordinates[], gVsDrawGrid[];
extern int gObjects[], gObjectNearby[], gObjectActive[], gObjectTransforms[], gObjectZ[];
extern int gSmallObjects[], gMissileTransforms[], gMissileCoordinates[], gSmallObjectActive[];
void buildObjectRotation(void *, void *);
void TransMatrix(void *, void *);
int chooseVsMesh(void *, int);
int linkMissionModel(void *, void *);
int linkMissileModel(void *);
void getBearing(void *, void *, void *);
void gsGetWorldTransform(void *, void *);
void gsGetScreenTransform(void *, void *);
void gsSetTransform(void *);
void gsTransformLight(void *);
void GsSortObject4(void *, void *, int, void *);

#define SCRATCH ((void *)0x1F800000)
#define FIELD(name, offset) (*(int *)((u8 *)(name) + (offset)))

void drawVsObjects(void *ot, int player) {
    s16 rotation[4];
    int position[4];
    int bearing[4];
    register int off __asm__("$16"); /* FAKE(asm): preserve register allocation */
    register int side __asm__("$17"); /* FAKE(asm): preserve register allocation */
    register int matrix __asm__("$17"); /* FAKE(asm): preserve register allocation */
    register int i __asm__("$18"); /* FAKE(asm): preserve register allocation */
    register int *view __asm__("$19"); /* FAKE(asm): preserve register allocation */
    register int stride __asm__("$20"); /* FAKE(asm): preserve register allocation */
    register void *order __asm__("$21") = ot; /* FAKE(asm): preserve register allocation */
    register int transforms __asm__("$22"); /* FAKE(asm): preserve register allocation */
    register int models __asm__("$23"); /* FAKE(asm): preserve register allocation */
    int missiles;
    register int v __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int u __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register int a __asm__("$4"); /* FAKE(asm): preserve register allocation */
    register int b __asm__("$5"); /* FAKE(asm): preserve register allocation */
    register int c __asm__("$6"); /* FAKE(asm): preserve register allocation */

    side = player;
    __asm__("" : "=r"(side) : "0"(side)); /* FAKE(asm): preserve load and argument order */
    v = side * 7;
    u = v * 28;
    v = (int)gTerrainView;
    view = (int *)(u + v);
    if (side || gViewMode == 3) {
        b = (int)gPlayerFlights + 40;
        __asm__("" : "=r"(b) : "0"(b)); /* FAKE(asm): preserve load and argument order */
        if (*(int *)b) {
            u = 360;
            __asm__("" : "=r"(u) : "0"(u)); /* FAKE(asm): preserve load and argument order */
            rotation[0] = *(int *)(b + 52) / u;
            rotation[1] = *(int *)(b + 56) / u;
            rotation[2] = *(int *)(b + 60) / u;
            u = *(int *)(b + 32);
            v = view[0];
            u -= v;
            u /= 4096;
            position[0] = u;
            u = gPlayerFlightY;
            v = view[1];
            u -= v;
            u /= 4096;
            position[1] = u;
            u = gPlayerFlightZ;
            v = view[2];
            u -= v;
            u /= 4096;
            position[2] = u;
            buildObjectRotation(rotation, gPlayerFlights + 44);
            TransMatrix(gPlayerFlights + 44, position);
            if (chooseVsMesh(gPlayerFlights + 0, 0) != 3) {
                off = (int)gPlayerFlights + 172;
                __asm__("" : "=r"(off) : "0"(off)); /* FAKE(asm): preserve load and argument order */
                *(int *)off = 0;
                gsGetWorldTransform((void *)off, gVelocityMatrix);
                gsTransformLight(gVelocityMatrix);
                gsGetScreenTransform((void *)off, gVelocityMatrix);
                gsSetTransform(gVelocityMatrix);
                GsSortObject4((void *)(off + 80), order, 3, SCRATCH);
            }
        }
    }
    v = 3;
    if (!side || gViewMode == v) {
        b = (int)gPlayerFlights + 1008;
        __asm__("" : "=r"(b) : "0"(b)); /* FAKE(asm): preserve load and argument order */
        if (*(int *)b) {
            u = 360;
            __asm__("" : "=r"(u) : "0"(u)); /* FAKE(asm): preserve load and argument order */
            rotation[0] = *(int *)(b + 52) / u;
            rotation[1] = *(int *)(b + 56) / u;
            rotation[2] = *(int *)(b + 60) / u;
            u = *(int *)(b + 32);
            v = view[0];
            u -= v;
            u /= 4096;
            position[0] = u;
            u = FIELD(gPlayerFlights, 1044);
            v = view[1];
            u -= v;
            u /= 4096;
            position[1] = u;
            u = FIELD(gPlayerFlights, 1048);
            v = view[2];
            u -= v;
            u /= 4096;
            position[2] = u;
            buildObjectRotation(rotation, gPlayerFlights + 286);
            TransMatrix(gPlayerFlights + 286, position);
            if (chooseVsMesh(gPlayerFlights + 242, 1) != 3) {
                off = (int)gPlayerFlights + 1140;
                __asm__("" : "=r"(off) : "0"(off)); /* FAKE(asm): preserve load and argument order */
                *(int *)off = 0;
                gsGetWorldTransform((void *)off, gVelocityMatrix);
                gsTransformLight(gVelocityMatrix);
                gsGetScreenTransform((void *)off, gVelocityMatrix);
                gsSetTransform(gVelocityMatrix);
                GsSortObject4((void *)(off + 80), order, 3, SCRATCH);
            }
        }
    }
    i = 0;
    gsTransformLight(gDropMatrix);
    stride = 360;
    transforms = (int)gObjectCoordinates + 4;
    models = (int)gObjects + 252;
    __asm__("" : "=r"(stride), "=r"(transforms), "=r"(models) : "0"(stride), "1"(transforms), "2"(models)); /* FAKE(asm): preserve load and argument order */
    for (; i < 63; i++) {
        v = i * 7;
        u = v * 7;
        off = u << 3;
        if (!FIELD(gObjectNearby, off) || !FIELD(gObjectActive, off) || !FIELD(gObjects, off + 40))
            continue;
        a = (int)gObjects;
        if (linkMissionModel((void *)(off + a), view) == 3)
            continue;
        rotation[0] = FIELD(gObjects, off + 92) / stride;
        rotation[1] = FIELD(gObjects, off + 96) / stride;
        rotation[2] = FIELD(gObjects, off + 100) / stride;
        u = FIELD(gObjectTransforms, off);
        v = view[0];
        u -= v;
        u /= 4096;
        position[0] = u;
        u = i * 7;
        v = u * 56;
        u = FIELD(gObjects, v + 76);
        v = view[1];
        u -= v;
        u /= 4096;
        position[1] = u;
        u = i * 7;
        v = u * 56;
        u = FIELD(gObjectZ, v);
        v = view[2];
        u -= v;
        v = i << 3;
        u /= 4096;
        position[2] = u;
        v -= i;
        off = v * 56;
        matrix = off + transforms;
        buildObjectRotation(rotation, (void *)matrix);
        TransMatrix((void *)matrix, position);
        a = transforms - 4;
        b = (int)gVelocityMatrix;
        gsGetScreenTransform((void *)(off + a), (void *)b);
        gsSetTransform(gVelocityMatrix);
        GsSortObject4((void *)(off + models), order, 3, SCRATCH);
    }
    i = 0;
    gsGetWorldTransform(gGridCoordinates, gVelocityMatrix);
    gsTransformLight(gVelocityMatrix);
    if (gTerrainCount > 0) {
        stride = (int)gGridCoordinates;
        matrix = (int)gVsDrawGrid;
        do {
            v = i * 7;
            off = v * 28;
            gsGetScreenTransform((void *)(off + stride), SCRATCH);
            gsSetTransform(SCRATCH);
            GsSortObject4((void *)(off + matrix), order, 3, SCRATCH);
            v = gTerrainCount;
            i++;
        } while (i < v);
    }
    i = 0;
    models = (int)gSmallObjects;
    missiles = (int)gMissileTransforms;
    stride = (int)gMissileCoordinates + 4;
    transforms = (int)gSmallObjectActive + 204;
    __asm__("" : "=r"(models), "=r"(missiles), "=r"(stride), "=r"(transforms) /* FAKE(asm): preserve load and argument order */
            : "0"(models), "1"(missiles), "2"(stride), "3"(transforms));
    for (; i < 16; i++) {
        v = i * 37;
        off = v << 3;
        if (!FIELD(gSmallObjectActive, off) || !FIELD(gSmallObjects, off + 40))
            continue;
        if (!linkMissileModel((void *)(off + models)))
            continue;
        if (FIELD(gSmallObjectActive, off) == 1) {
            getBearing((void *)(off + missiles), view, bearing);
            v = view[5];
            a = -0x5A000;
            u = 0xB3FFF;
            if ((unsigned)(v + a) <= (unsigned)u &&
                !(v = (unsigned)(FIELD(gSmallObjects, off + 92) + a) > (unsigned)u)) {
                v = bearing[0];
                u = v * 3;
                v = u * 120;
                FIELD(gSmallObjects, off + 100) = v + 0x10E000;
            } else {
                a = i * 36;
                v = bearing[0];
                a = (a + i) << 3;
                u = v * 3;
                v = u * 120;
                FIELD(gSmallObjects, a + 100) = v + 0x5A000;
            }
        }
        off = i * 296;
        v = FIELD(gSmallObjects, off + 92);
        u = 360;
        __asm__("" : "=r"(u) : "0"(u)); /* FAKE(asm): preserve load and argument order */
        rotation[0] = v / u;
        rotation[1] = FIELD(gSmallObjects, off + 96) / u;
        rotation[2] = FIELD(gSmallObjects, off + 100) / u;
        v = FIELD(gMissileTransforms, off);
        u = view[0];
        position[0] = (v - u) >> 12;
        v = FIELD(gSmallObjects, off + 76);
        u = view[1];
        matrix = off + stride;
        position[1] = (v - u) >> 12;
        v = FIELD(gSmallObjects, off + 80);
        u = view[2];
        b = matrix;
        a = (int)rotation;
        __asm__("" : : "r"(a), "r"(b)); /* FAKE(asm): preserve load and argument order */
        position[2] = (v - u) >> 12;
        buildObjectRotation((void *)a, (void *)b);
        TransMatrix((void *)matrix, position);
        FIELD(gMissileCoordinates, off) = 0;
        a = stride - 4;
        gsGetScreenTransform((void *)(off + a), SCRATCH);
        gsSetTransform(SCRATCH);
        GsSortObject4((void *)(off + transforms), order, 3, SCRATCH);
    }
}
