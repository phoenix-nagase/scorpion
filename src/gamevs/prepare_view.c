#include "types.h"

extern int gTerrainView[], gViewMode, gViewRise, gViewedObject, gFlightObjects[];
extern int gVsPreviewPitch[], gVsPreviewYaw[], gVsPreviewRoll[];
extern int gPlayerFlightX[], gPlayerFlightY[], gPlayerFlightZ[];
extern int gVelocityMatrix[], gDropMatrix[], gCameraView[], gTerrainAltitude, gTargetView;
void buildObjectRotation(void *, void *);
void gsLoadRotation(void *);
void SetTransMatrix(void *);
void RotTrans(void *, void *, void *);
int getTerrainHeight(void *);
void GsSetView2(void *);

#define FIELD(name, off) (*(int *)((u8 *)(name) + (off)))

void prepareVersusView(int player) {
    int delta[4];
    s16 point[4];
    int flags[2];
    register int off __asm__("$16"); /* FAKE(asm): preserve register allocation */
    register s16 *pointA __asm__("$17"); /* FAKE(asm): preserve register allocation */
    register s16 *pointB __asm__("$16"); /* FAKE(asm): preserve register allocation */
    register int objects __asm__("$17"); /* FAKE(asm): preserve register allocation */
    register int *view __asm__("$18"); /* FAKE(asm): preserve register allocation */
    register int v __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int u __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register int a __asm__("$4"); /* FAKE(asm): preserve register allocation */
    register int b __asm__("$5"); /* FAKE(asm): preserve register allocation */

    v = player * 7;
    u = v * 28;
    v = (int)gTerrainView;
    view = (int *)(u + v);
    u = gViewMode;
    view[9] = view[10] = view[11] = 0;
    if (u != 3)
        gViewRise = 0;
    __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
    switch (gViewMode) {
    case 0:
        v = player * 968;
        view[5] = FIELD(gVsPreviewPitch, v);
        view[6] = FIELD(gVsPreviewYaw, v);
        view[7] = FIELD(gVsPreviewRoll, v);
        view[0] = FIELD(gPlayerFlightX, v);
        view[1] = FIELD(gPlayerFlightY, v);
        view[2] = FIELD(gPlayerFlightZ, v);
        break;
    case 1:
        off = player * 968;
        v = FIELD(gVsPreviewPitch, off);
        u = 360;
        __asm__("" : "=r"(u) : "0"(u)); /* FAKE(asm): preserve load and argument order */
        view[5] = v;
        v /= u;
        point[0] = v;
        v = FIELD(gVsPreviewYaw, off);
        view[6] = v;
        v /= u;
        point[1] = v;
        v = FIELD(gVsPreviewRoll, off);
        view[7] = v;
        v /= u;
        pointA = point;
        b = (int)gVelocityMatrix;
        a = (int)pointA;
        __asm__("" : : "r"(a), "r"(b)); /* FAKE(asm): preserve load and argument order */
        point[2] = v;
        buildObjectRotation((void *)a, (void *)b);
        gsLoadRotation(gVelocityMatrix);
        SetTransMatrix(gDropMatrix);
        point[0] = 0;
        point[1] = -52;
        point[2] = -300;
        RotTrans(pointA, delta, flags);
        v = delta[0];
        u = FIELD(gPlayerFlightX, off);
        view[0] = (v << 12) + u;
        v = delta[1];
        u = FIELD(gPlayerFlightY, off);
        view[1] = (v << 12) + u;
        v = delta[2];
        u = FIELD(gPlayerFlightZ, off);
        view[2] = (v << 12) + u;
        break;
    case 2:
        u = gViewedObject;
        objects = (int)gFlightObjects;
        u = (u << 2) + objects;
        v = *(int *)(*(int *)u + 92);
        a = 360;
        __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
        view[5] = v;
        v /= a;
        point[0] = v;
        v = *(int *)(*(int *)u + 96);
        view[6] = v;
        v /= a;
        point[1] = v;
        v = *(int *)(*(int *)u + 100);
        view[7] = v;
        v /= a;
        pointB = point;
        b = (int)gVelocityMatrix;
        a = (int)pointB;
        __asm__("" : : "r"(a), "r"(b)); /* FAKE(asm): preserve load and argument order */
        point[2] = v;
        buildObjectRotation((void *)a, (void *)b);
        gsLoadRotation(gVelocityMatrix);
        SetTransMatrix(gDropMatrix);
        point[0] = 0;
        point[1] = -50;
        point[2] = -250;
        RotTrans(pointB, delta, flags);
        a = (gViewedObject << 2) + objects;
        u = *(int *)a;
        v = delta[0];
        u = *(int *)(u + 72);
        view[0] = (v << 12) + u;
        u = *(int *)a;
        v = delta[1];
        u = *(int *)(u + 76);
        view[1] = (v << 12) + u;
        u = *(int *)a;
        v = delta[2];
        u = *(int *)(u + 80);
        view[2] = (v << 12) + u;
        break;
    case 3:
        v = player * 968;
        u = FIELD(gPlayerFlightX, v);
        b = gViewRise;
        view[0] = u;
        a = FIELD(gPlayerFlightY, v);
        u = (b << 14) + a;
        view[1] = u - 0x190000;
        v = FIELD(gPlayerFlightZ, v);
        gViewRise = b - 1;
        view[6] = 0;
        view[7] = 0;
        view[2] = v;
        view[5] = 0x10E000;
        gTargetView = 1;
        break;
    }
    v = getTerrainHeight(view);
    u = view[1];
    u -= v << 12;
    v = view[5];
    gTerrainAltitude = u;
    u = 360;
    __asm__("" : "=r"(u) : "0"(u)); /* FAKE(asm): preserve load and argument order */
    point[0] = v / u;
    point[1] = view[6] / u;
    v = view[7] / u;
    b = (int)(view + 26);
    a = (int)point;
    __asm__("" : : "r"(a), "r"(b)); /* FAKE(asm): preserve load and argument order */
    point[2] = v;
    buildObjectRotation((void *)a, (void *)b);
    GsSetView2(gCameraView);
}
