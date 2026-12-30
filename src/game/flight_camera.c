#include "types.h"

extern int gViewMode, gViewRotation[], gPlayerRotation[], gTerrainView[], gRangeOrigin[];
extern int gRangeOriginY, gRangeOriginZ, gHorizonAltitude, gTerrainHeightInput;
extern int gTrailFrame, gFlightRule, gTargetView, gFlightObjects[], gModelViewParent;
extern int gVelocityMatrix[], gDropMatrix[], D_800A31EC, gCameraLift, gCameraFlightIndex;
extern int gViewTranslation[], gCameraStepX[], gCameraStepY, gCameraStepZ, gCameraFocus[];
extern void buildObjectRotation(int, int), gsLoadRotation(int), SetTransMatrix(int);
extern void RotTrans(int, int, int), getViewAngles(int, int, int), GsSetView2(int);
extern int lookupSinQ12(int), lookupCosQ12(int), atanQ12(int), gsLengthRoot(int);
extern int getTerrainHeight(int);

#define W(base, off) (*(int *)((int)(base) + (off)))
#define DEGREE(n) do { \
    temp = ((n) << 1) + (n); \
    value = (temp << 4) - temp; \
    value <<= 3; \
} while (0)

void updateFlightCamera(void) {
    static void *const states[] = {&&cockpit, &&chase, &&follow, &&orbit, &&start,
                                   &&pullUp, &&drift, &&circle, &&depart};
    /* FAKE(asm): preserve the original register allocation */
    register int ptr __asm__("$16");
    register int view __asm__("$17");
    register int list __asm__("$18");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");
    register int b __asm__("$5");
    register int c __asm__("$6");
    register int d __asm__("$7");
    register int height __asm__("$8");
    int pos[4];
    s16 vec[4];
    int aim[2], flags[8];

    temp = gViewMode;
    value = (int)gViewTranslation;
    __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
    W(value, 8) = 0;
    W(value, 4) = 0;
    W(value, 0) = 0;
    value = 8;
    __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
    if ((unsigned)value < (unsigned)temp) goto done; /* FAKE(goto): preserve the shared control path */
    value = temp << 2;
    goto **(void **)((char *)states + value); /* FAKE(goto): reproduce the indexed state dispatch */
cockpit:
    a = (int)gPlayerRotation;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    value = W(a, 0);
    temp = (int)gViewRotation;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    W(temp, 0) = value;
    b = W(a, 4);
    W(temp, 4) = b;
    W(temp, 8) = W(a, 8);
    W(temp, -20) = W(a, -20);
    W(temp, -16) = W(a, -16);
    value = W(a, -12);
    c = temp + 4;
    W(temp, -12) = value;
    temp = W(a, 176);
    if (temp != 2) goto done; /* FAKE(goto): preserve the shared control path */
    temp = c;
    __asm__("" : : "r"(temp)); /* FAKE(asm): preserve load and argument order */
    a = b;
    if (gTrailFrame & 1) {
        value = a - 8192;
    } else {
        value = a + 8192;
    }
    W(temp, 0) = value;
    goto done; /* FAKE(goto): preserve the shared control path */
chase:
    ptr = (int)gPlayerRotation;
    __asm__("" : "=r"(ptr) : "0"(ptr)); /* FAKE(asm): preserve load and argument order */
    value = W(ptr, 0);
    view = (int)gViewRotation;
    temp = 360;
    __asm__("" : "=r"(view), "=r"(temp) : "0"(view), "1"(temp)); /* FAKE(asm): preserve load and argument order */
    W(view, 0) = value;
    vec[0] = value / temp;
    value = W(ptr, 4);
    W(view, 4) = value;
    vec[1] = value / temp;
    value = W(ptr, 8);
    W(view, 8) = value;
    value /= temp;
    list = (int)vec;
    b = (int)gVelocityMatrix;
    a = list;
    __asm__("" : : "r"(a), "r"(b)); /* FAKE(asm): preserve load and argument order */
    vec[2] = value;
    buildObjectRotation(a, b);
    gsLoadRotation((int)gVelocityMatrix);
    SetTransMatrix((int)gDropMatrix);
    vec[0] = 0;
    vec[1] = -52;
    vec[2] = -280;
    RotTrans(list, (int)pos, (int)flags);
    value = pos[0];
    temp = W(ptr, -20);
    W(view, -20) = (value << 12) + temp;
    value = pos[1];
    temp = W(ptr, -16);
    W(view, -16) = (value << 12) + temp;
    value = pos[2];
    temp = W(ptr, -12);
    W(view, -12) = (value << 12) + temp;
    goto done; /* FAKE(goto): preserve the shared control path */
follow:
    temp = gCameraFlightIndex;
    list = (int)gFlightObjects;
    temp <<= 2;
    temp += list;
    value = W(temp, 0);
    value = W(value, 92);
    ptr = (int)gViewRotation;
    a = 360;
    __asm__("" : "=r"(ptr), "=r"(a) : "0"(ptr), "1"(a)); /* FAKE(asm): preserve load and argument order */
    W(ptr, 0) = value;
    vec[0] = value / a;
    value = W(temp, 0);
    value = W(value, 96);
    W(ptr, 4) = value;
    vec[1] = value / a;
    value = W(temp, 0);
    value = W(value, 100);
    W(ptr, 8) = value;
    value /= a;
    view = (int)vec;
    b = (int)gVelocityMatrix;
    a = view;
    __asm__("" : : "r"(a), "r"(b)); /* FAKE(asm): preserve load and argument order */
    vec[2] = value;
    buildObjectRotation(a, b);
    gsLoadRotation((int)gVelocityMatrix);
    SetTransMatrix((int)gDropMatrix);
    vec[0] = 0;
    vec[1] = -52;
    vec[2] = -300;
    RotTrans(view, (int)pos, (int)flags);
    a = gCameraFlightIndex;
    a <<= 2;
    a += list;
    temp = W(a, 0);
    value = pos[0];
    temp = W(temp, 72);
    W(ptr, -20) = (value << 12) + temp;
    temp = W(a, 0);
    value = pos[1];
    temp = W(temp, 76);
    W(ptr, -16) = (value << 12) + temp;
    temp = W(a, 0);
    value = pos[2];
    temp = W(temp, 80);
    W(ptr, -12) = (value << 12) + temp;
    goto done; /* FAKE(goto): preserve the shared control path */
orbit:
    value = gPlayerRotation[13];
    temp = 360;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    value /= temp;
    vec[2] = 0;
    vec[0] = 0;
    a = (int)vec;
    b = (int)gVelocityMatrix;
    __asm__("" : : "r"(a), "r"(b)); /* FAKE(asm): preserve load and argument order */
    vec[1] = value;
    buildObjectRotation(a, b);
    gsLoadRotation((int)gVelocityMatrix);
    SetTransMatrix((int)gDropMatrix);
    if (gFlightRule) {
        value = -100;
        temp = *(u16 *)&D_800A31EC;
        value -= temp;
        temp = D_800A31EC;
        vec[0] = 0;
        vec[1] = value;
        value = -380;
        temp <<= 1;
        vec[2] = value - temp;
    } else {
        view = D_800A31EC;
        ptr = 1536;
        if (view > 1024) view = 1024;
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        a = D_800A31EC;
        view = ptr - view;
        a += 128;
        value = lookupSinQ12(a << 4);
        temp = (value << 1) + value;
        temp <<= 7;
        temp /= view;
        a = D_800A31EC;
        ptr = view - ptr;
        ptr -= 256;
        vec[1] = ptr;
        a += 128;
        a <<= 4;
        __asm__("" : : "r"(a)); /* FAKE(asm): preserve load and argument order */
        vec[0] = temp;
        value = lookupCosQ12(a);
        temp = (value << 1) + value;
        temp <<= 7;
        vec[2] = temp / view;
    }
    RotTrans((int)vec, (int)pos, (int)flags);
    b = (int)gRangeOrigin;
    __asm__("" : "=r"(b) : "0"(b)); /* FAKE(asm): preserve load and argument order */
    value = pos[0];
    temp = W(b, 0);
    ptr = (int)gTerrainView;
    __asm__("" : "=r"(ptr) : "0"(ptr)); /* FAKE(asm): preserve load and argument order */
    W(ptr, 0) = (value << 12) + temp;
    value = pos[1];
    temp = W(b, 4);
    a = ptr;
    W(ptr, 4) = (value << 12) + temp;
    value = pos[2];
    temp = W(b, 8);
    c = (int)aim;
    __asm__("" : : "r"(a), "r"(b), "r"(c)); /* FAKE(asm): preserve load and argument order */
    W(ptr, 8) = (value << 12) + temp;
    getViewAngles(a, b, c);
    W(ptr, 20) = -81920;
    value = aim[1];
    DEGREE(value);
    W(ptr, 24) = value;
    value = D_800A31EC;
    W(ptr, 28) = 0;
    D_800A31EC = value + 1;
    gTargetView = 3;
    goto done; /* FAKE(goto): preserve the shared control path */
start:
    vec[0] = 0;
    view = (int)gPlayerRotation + 4;
    __asm__("" : "=r"(view) : "0"(view)); /* FAKE(asm): preserve load and argument order */
    value = W(view, 0);
    temp = 360;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    value /= temp;
    vec[2] = 0;
    ptr = (int)vec;
    a = ptr;
    b = (int)gVelocityMatrix;
    __asm__("" : : "r"(a), "r"(b)); /* FAKE(asm): preserve load and argument order */
    vec[1] = value;
    buildObjectRotation(a, b);
    gsLoadRotation((int)gVelocityMatrix);
    SetTransMatrix((int)gDropMatrix);
    vec[0] = 0;
    vec[1] = 0;
    vec[2] = -360;
    RotTrans(ptr, (int)pos, (int)flags);
    value = pos[0];
    temp = W(view, -24);
    gTerrainView[0] = (value << 12) + temp;
    if (gFlightRule) {
        value = 0x3000000;
        temp = gRangeOriginY;
        temp += value;
        value = 20;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        temp /= value;
        value = W(view, -20);
        view = temp + value;
    } else {
        value = 0x3000000;
        temp = gRangeOriginY;
        temp += value;
        value = 3;
        __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
        temp /= value;
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        value = gRangeOriginY;
        view = value - temp;
    }
    c = (int)&gHorizonAltitude;
    __asm__("" : "=r"(c) : "0"(c)); /* FAKE(asm): preserve load and argument order */
    W(c, 0) = view;
    a = (int)&gRangeOriginZ;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    b = pos[2];
    temp = W(a, 0);
    value = b << 12;
    W(c, 4) = value + temp;
    value = W(a, -4);
    a = pos[0];
    a *= a;
    __asm__("nop\n\tnop" : "=r"(a) : "0"(a)); /* FAKE(asm): retain padding after mflo */
    b *= b;
    __asm__("nop" : "=r"(b) : "0"(b)); /* FAKE(asm): retain padding after mflo */
    view = value - view;
    view >>= 12;
    temp = gsLengthRoot(a + b);
    if (!temp) temp = 1;
    a = view << 12;
    a /= temp;
    value = atanQ12(a);
    c = (int)gViewRotation;
    __asm__("" : "=r"(c) : "0"(c)); /* FAKE(asm): preserve load and argument order */
    value = -value;
    DEGREE(value);
    W(c, 0) = value;
    b = 360;
    __asm__("" : "=r"(b) : "0"(b)); /* FAKE(asm): preserve load and argument order */
    value /= b;
    d = (int)gPlayerRotation + 4;
    __asm__("" : "=r"(d) : "0"(d)); /* FAKE(asm): preserve load and argument order */
    a = W(d, 0);
    W(c, 4) = a;
    value &= 4095;
    DEGREE(value);
    W(c, 0) = value;
    a /= b;
    W(c, 8) = 0;
    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
    W(c, 8) = 0;
    a &= 4095;
    DEGREE(a);
    W(c, 4) = value;
    value = W(d, -20);
    temp = -0x3000000;
    if (value >= temp) goto done; /* FAKE(goto): preserve the shared control path */
    gViewMode = 5;
    gCameraLift = 0;
    D_800A31EC = 30;
    goto done; /* FAKE(goto): preserve the shared control path */
pullUp:
    vec[0] = 0;
    ptr = (int)gPlayerRotation + 4;
    __asm__("" : "=r"(ptr) : "0"(ptr)); /* FAKE(asm): preserve load and argument order */
    value = W(ptr, 0);
    temp = 360;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    value /= temp;
    vec[2] = 0;
    view = (int)vec;
    a = view;
    b = (int)gVelocityMatrix;
    __asm__("" : : "r"(a), "r"(b)); /* FAKE(asm): preserve load and argument order */
    vec[1] = value;
    buildObjectRotation(a, b);
    gsLoadRotation((int)gVelocityMatrix);
    SetTransMatrix((int)gDropMatrix);
    vec[0] = 0;
    a = view;
    value = *(u16 *)&gCameraLift;
    b = (int)pos;
    c = (int)flags;
    vec[1] = -value;
    __asm__("" : : "r"(a), "r"(b), "r"(c)); /* FAKE(asm): preserve load and argument order */
    vec[2] = -360;
    RotTrans(a, b, c);
    d = pos[0];
    value = d << 12;
    d *= d;
    __asm__("nop" : "=r"(d) : "0"(d)); /* FAKE(asm): retain padding after mflo */
    temp = W(ptr, -24);
    c = (int)gTerrainView;
    __asm__("" : "=r"(c) : "0"(c)); /* FAKE(asm): preserve load and argument order */
    W(c, 0) = value + temp;
    b = pos[1];
    height = W(ptr, -20);
    b <<= 12;
    b += height;
    W(c, 4) = b;
    a = pos[2];
    value = a << 12;
    a *= a;
    __asm__("nop" : "=r"(a) : "0"(a)); /* FAKE(asm): retain padding after mflo */
    temp = W(ptr, -16);
    value += temp;
    temp = gCameraLift;
    W(c, 8) = value;
    value = (temp << 2) + temp;
    value <<= 10;
    view = height - value;
    view -= b;
    view >>= 12;
    temp = gsLengthRoot(d + a);
    if (!temp) temp = 1;
    if (++gCameraLift > 52) {
        gCameraLift = 52;
        a = (int)gPlayerRotation;
        __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
        if (!W(a, 0) && !--D_800A31EC) {
            gViewMode = 6;
            W(a, 256) = 1024;
            gCameraStepX[0] = W(a, 32);
            gCameraStepY = W(a, 36);
            gCameraStepZ = W(a, 40);
        }
    }
    a = view << 12;
    a /= temp;
    value = atanQ12(a);
    b = (int)gViewRotation;
    __asm__("" : "=r"(b) : "0"(b)); /* FAKE(asm): preserve load and argument order */
    value = -value;
    DEGREE(value);
    W(b, 0) = value;
    a = 360;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    value /= a;
    d = (int)gPlayerRotation + 4;
    __asm__("" : "=r"(d) : "0"(d)); /* FAKE(asm): preserve load and argument order */
    c = W(d, 0);
    value &= 4095;
    DEGREE(value);
    W(b, 0) = value;
    a = c / a;
    W(b, 8) = 0;
    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
    W(b, 8) = 0;
    W(b, 4) = c;
    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
    a &= 4095;
    DEGREE(a);
    W(b, 4) = value;
    value = W(d, -4);
    W(b, 68) = c;
    W(b, 64) = value;
    W(b, 72) = W(d, 4);
    goto done; /* FAKE(goto): preserve the shared control path */
drift:
    temp = (int)gTerrainView;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    value = W(temp, 0);
    a = W(temp, 52);
    W(temp, 0) = value + a;
    value = W(temp, 4);
    a = W(temp, 56);
    W(temp, 4) = value + a;
    value = W(temp, 8);
    a = W(temp, 60);
    W(temp, 8) = value + a;
    a = (int)gRangeOrigin;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    W(temp, 68) = W(a, 0);
    W(temp, 72) = W(a, 4);
    W(temp, 76) = W(a, 8);
    goto done; /* FAKE(goto): preserve the shared control path */
circle:
    temp = (int)gCameraFocus;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    value = W(temp, 0);
    a = W(temp, -16);
    W(temp, 0) = value + a;
    value = W(temp, 4);
    a = W(temp, -12);
    W(temp, 4) = value + a;
    value = W(temp, 8);
    a = W(temp, -8);
    W(temp, 8) = value + a;
    vec[0] = 0;
    value = W(temp, 20);
    temp = 360;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    value /= temp;
    b = (int)gVelocityMatrix;
    vec[2] = 0;
    a = (int)vec;
    __asm__("" : : "r"(a), "r"(b)); /* FAKE(asm): preserve load and argument order */
    vec[1] = value;
    buildObjectRotation(a, b);
    gsLoadRotation((int)gVelocityMatrix);
    SetTransMatrix((int)gDropMatrix);
    a = D_800A31EC;
    value = 6144;
    value = lookupSinQ12(value - a);
    DEGREE(value);
    if (value < 0) value += 4095;
    vec[0] = value >> 12;
    value = *(u16 *)&gCameraLift;
    a = D_800A31EC;
    vec[1] = -value;
    value = 6144;
    value = lookupCosQ12(value - a);
    DEGREE(value);
    a = (int)vec;
    if (value < 0) value += 4095;
    vec[2] = value >> 12;
    RotTrans(a, (int)pos, (int)flags);
    ptr = (int)gTerrainView;
    __asm__("" : "=r"(ptr) : "0"(ptr)); /* FAKE(asm): preserve load and argument order */
    value = pos[0];
    temp = W(ptr, 68);
    a = ptr;
    W(ptr, 0) = (value << 12) + temp;
    value = pos[1];
    temp = W(ptr, 72);
    b = ptr + 68;
    W(ptr, 4) = (value << 12) + temp;
    value = pos[2];
    temp = W(ptr, 76);
    c = (int)aim;
    __asm__("" : : "r"(a), "r"(b), "r"(c)); /* FAKE(asm): preserve load and argument order */
    W(ptr, 8) = (value << 12) + temp;
    getViewAngles(a, b, c);
    temp = gCameraLift;
    value = (temp << 2) + temp;
    temp = gRangeOriginY;
    value <<= 10;
    view = temp - value;
    value = W(ptr, 4);
    view -= value;
    value = pos[0];
    value *= value;
    __asm__("nop" : "=r"(value) : "0"(value)); /* FAKE(asm): retain padding after mflo */
    a = pos[2];
    a *= a;
    __asm__("nop" : "=r"(a) : "0"(a)); /* FAKE(asm): retain padding after mflo */
    view >>= 12;
    temp = gsLengthRoot(value + a);
    if (!temp) temp = 1;
    a = view << 12;
    a /= temp;
    value = atanQ12(a);
    b = (int)gViewRotation;
    __asm__("" : "=r"(b) : "0"(b)); /* FAKE(asm): preserve load and argument order */
    value = -value;
    temp = (value << 1) + value;
    a = temp << 4;
    value = gCameraLift;
    a -= temp;
    a <<= 3;
    a -= value;
    W(b, 0) = a;
    value = aim[1];
    DEGREE(value);
    W(b, 4) = value;
    value = 360;
    __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
    a /= value;
    a &= 4095;
    temp = (a << 1) + a;
    value = (temp << 4) - temp;
    temp = D_800A31EC;
    value <<= 3;
    W(b, 0) = value;
    if (temp < 3840) {
        value = temp + 20;
        D_800A31EC = value;
    }
    else {
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        value = D_800A31EC;
        temp = value + 20;
        value -= 3840;
        value >>= 4;
        temp -= value;
        D_800A31EC = temp;
    }
    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
    if (D_800A31EC >= 4113) {
        gViewMode = 8;
        D_800A31EC = 0;
    }
    goto done; /* FAKE(goto): preserve the shared control path */
depart:
    ptr = (int)gCameraFocus;
    __asm__("" : "=r"(ptr) : "0"(ptr)); /* FAKE(asm): preserve load and argument order */
    W(ptr, 0) += W(ptr, -16);
    W(ptr, 4) += W(ptr, -12);
    W(ptr, 8) += W(ptr, -8);
    vec[0] = 0;
    value = W(ptr, 20);
    temp = 360;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    value /= temp;
    view = (int)vec;
    a = view;
    b = (int)gVelocityMatrix;
    __asm__("" : : "r"(a), "r"(b)); /* FAKE(asm): preserve load and argument order */
    vec[2] = 0;
    vec[1] = value;
    buildObjectRotation(a, b);
    gsLoadRotation((int)gVelocityMatrix);
    SetTransMatrix((int)gDropMatrix);
    vec[0] = 0;
    a = view;
    b = (int)pos;
    value = *(u16 *)&gCameraLift;
    temp = *(u16 *)&D_800A31EC;
    c = (int)flags;
    __asm__("" : : "r"(a), "r"(b), "r"(c)); /* FAKE(asm): preserve load and argument order */
    vec[1] = -value;
    value = -360;
    vec[2] = value - temp;
    RotTrans(a, b, c);
    c = pos[0];
    value = c << 12;
    c *= c;
    __asm__("nop" : "=r"(c) : "0"(c)); /* FAKE(asm): retain padding after mflo */
    temp = W(ptr, 0);
    W(ptr, -68) = value + temp;
    b = pos[1];
    value = W(ptr, 4);
    b <<= 12;
    b += value;
    W(ptr, -64) = b;
    a = pos[2];
    value = a << 12;
    a *= a;
    __asm__("nop" : "=r"(a) : "0"(a)); /* FAKE(asm): retain padding after mflo */
    temp = W(ptr, 8);
    value += temp;
    temp = gCameraLift;
    W(ptr, -60) = value;
    value = (temp << 2) + temp;
    temp = gRangeOriginY;
    value <<= 10;
    view = temp - value;
    view -= b;
    view >>= 12;
    temp = gsLengthRoot(c + a);
    if (!temp) temp = 1;
    a = view << 12;
    a /= temp;
    value = atanQ12(a);
    b = (int)gViewRotation;
    __asm__("" : "=r"(b) : "0"(b)); /* FAKE(asm): preserve load and argument order */
    value = -value;
    temp = (value << 1) + value;
    value = (temp << 4) - temp;
    temp = gCameraLift;
    value <<= 3;
    a = 360;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    value -= temp;
    W(b, 0) = value;
    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
    value /= a;
    value &= 4095;
    DEGREE(value);
    W(b, 0) = value;
    value = W(b, 4);
    value /= a;
    value &= 4095;
    DEGREE(value);
    W(b, 4) = value;
    value = D_800A31EC;
    W(b, 8) = 0;
    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
    W(b, 8) = 0;
    D_800A31EC = value + 10;
done:
    value = getTerrainHeight((int)gTerrainView);
    ptr = (int)&gHorizonAltitude;
    __asm__("" : "=r"(ptr) : "0"(ptr)); /* FAKE(asm): preserve load and argument order */
    temp = W(ptr, 0);
    value <<= 12;
    temp -= value;
    value = W(ptr, 16);
    gTerrainHeightInput = temp;
    temp = 360;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    vec[0] = value / temp;
    vec[1] = W(ptr, 20) / temp;
    value = W(ptr, 24) / temp;
    b = ptr + 100;
    a = (int)vec;
    __asm__("" : : "r"(a), "r"(b)); /* FAKE(asm): preserve load and argument order */
    vec[2] = value;
    buildObjectRotation(a, b);
    a = (int)&gModelViewParent;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    ptr += 96;
    W(a, 0) = ptr;
    GsSetView2(a - 32);
}
