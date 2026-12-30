#include "types.h"

typedef struct {
    int type, pad04[8], model, pad28[3], active;
    u8 pad38[0x14];
    int y, z, field54, speed, pitch, yaw, roll;
    u8 pad68[0xA4];
    int state;
    u8 pad110[0x30];
    int rate;
    u8 pad144[0x28];
    int shakeY;
    u8 pad170[0x1F8];
    int limits[16];
} VsAltFlight;

extern int gPitchSector, gYawSector, gRollAngle, gAltitudeStep;
extern int gPitchInputScale, gRollInputScale, gInputDistance;
extern void readPlayerFlightInput(int);
extern void updateAlternateSpeed(VsAltFlight *);
extern void updatePitchControl(VsAltFlight *);
extern void updateRollControl(VsAltFlight *);
extern void updateManualControl(VsAltFlight *);
extern int gsLengthRoot(int);

typedef struct { s16 x, y, z, pad; } ShortVector;
typedef struct { s16 m[3][3]; s32 t[3]; } Matrix;
extern Matrix gDropMatrix, gVelocityMatrix;
extern void SetTransMatrix(Matrix *), gsLoadRotation(Matrix *);
extern Matrix *buildObjectRotation(ShortVector *, Matrix *);
extern void gsTransposeMatrix(Matrix *, Matrix *);
extern int projectFlightPoint(ShortVector *, ShortVector *);
extern int gTextTableIndex;
extern char gTerrainPitch[], gTerrainYaw[], gTerrainRoll[];
extern char gPlayerFlightX[], gPlayerFlightY[], gPlayerFlightZ[];
extern char gTerrainView[], gTerrainViewY[], gTerrainViewZ[];

void processAlternateFlightControl(int player, VsAltFlight *src) {
    ShortVector v, point;
    Matrix m;
    /* FAKE(asm): preserve the original register allocation */
    register int slot __asm__("$19") = player;
    register VsAltFlight *obj __asm__("$18");
    register Matrix *matrix __asm__("$17");
    register int off __asm__("$16");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");
    register int b __asm__("$5");
    register int *limit __asm__("$4");

    __asm__("" : "=r"(slot) : "0"(slot)); /* FAKE(asm): preserve load and argument order */
    value = slot * 7;
    off = value * 7;
    off <<= 2;
    value = *(int *)(gTerrainPitch + off);
    temp = 360;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    v.x = value / temp;
    v.y = *(int *)(gTerrainYaw + off) / temp;
    value = *(int *)(gTerrainRoll + off) / temp;
    obj = src;
    matrix = &m;
    b = (int)matrix;
    a = (int)&v;
    __asm__("" : "=r"(a), "=r"(b) : "0"(a), "1"(b)); /* FAKE(asm): preserve load and argument order */
    v.z = value;
    buildObjectRotation((ShortVector *)a, (Matrix *)b);
    gsTransposeMatrix(matrix, &gVelocityMatrix);
    gsLoadRotation(&gVelocityMatrix);
    SetTransMatrix(&gDropMatrix);
    value = slot ^ 1;
    __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
    temp = value * 968;
    value = *(int *)(gPlayerFlightX + temp);
    a = *(int *)(gTerrainView + off);
    v.x = (value - a) >> 12;
    value = *(int *)(gPlayerFlightY + temp);
    a = *(int *)(gTerrainViewY + off);
    v.y = (value - a) >> 12;
    value = *(int *)(gPlayerFlightZ + temp);
    temp = *(int *)(gTerrainViewZ + off);
    b = (int)&point;
    a = (int)&v;
    __asm__("" : "=r"(a), "=r"(b) : "0"(a), "1"(b)); /* FAKE(asm): preserve load and argument order */
    v.z = (value - temp) >> 12;
    projectFlightPoint((ShortVector *)a, (ShortVector *)b);
    if (gTextTableIndex) point.y -= 240;
    value = (u16)point.x;
    /* Both screen tests in the versus build use the horizontal coordinate. */
    a = value << 16;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    temp = (a >> 16) - 160;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    if (__builtin_abs(temp) < 160) {
        a = (a >> 16) - 120;
        if (__builtin_abs(a) < 120) {
            value = temp * temp;
            __asm__("nop\n\tnop" : "=r"(value) : "0"(value)); /* FAKE(asm): retain padding after mflo */
            a *= a;
            __asm__("nop" : "=r"(a) : "0"(a)); /* FAKE(asm): retain padding after mflo */
            value = gsLengthRoot(value + a) << 8;
            temp = 200;
            __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
            value /= temp;
            goto scale; /* FAKE(goto): share the control path */
        }
    }
    value = 256;
scale:
    gInputDistance = value;
    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
    temp = gInputDistance;
    value = 636;
    __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
    temp <<= 8;
    value = temp / value;
    gPitchInputScale = value + 153;
    value = 1260;
    __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
    temp /= value;
    gRollInputScale = temp + 204;

    temp = obj->pitch;
    temp -= 0x5A000;
    value = 0xB3FFF;
    __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
    value = (unsigned)value < (unsigned)temp;
    temp = 360;
    if (!value) {
        value = obj->yaw;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        value /= temp;
        gYawSector = (value + 0x800) & 0xFFF;
        value = obj->pitch / temp;
        gPitchSector = ((value - 0x400) & 0x7FF) ^ 0x7FF;
        value = obj->roll / temp;
        value += 0x800;
    } else {
        value = obj->yaw;
        __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
        value /= temp;
        gYawSector = value & 0xFFF;
        value = obj->pitch / temp;
        gPitchSector = (value + 0x400) & 0x7FF;
        value = obj->roll / temp;
    }
    gRollAngle = value & 0xFFF;
    readPlayerFlightInput(slot);
    updateAlternateSpeed(obj);
    value = gPitchSector;
    if (value >= 0x200) {
        __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
        value = gPitchSector;
        if (value < 0x600) {
            value = gRollAngle - 0x200;
            if ((unsigned)value <= 0xC00) goto roll; /* FAKE(goto): share the control path */
            updatePitchControl(obj);
            goto done; /* FAKE(goto): share the control path */
        }
        value = gPitchSector;
        if (value < 0x700) {
            value = gRollAngle - 0x400;
            if ((unsigned)value <= 0x800) {
roll:
                updateRollControl(obj);
                goto done; /* FAKE(goto): share the control path */
            }
        }
    }
    updateManualControl(obj);
done:
    value = obj->pitch;
    a = 360;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    value /= a;
    obj->pitch = (value & 0xFFF) * 360;
    value = obj->yaw / a;
    obj->yaw = (value & 0xFFF) * 360;
    value = obj->roll / a;
    obj->roll = (value & 0xFFF) * 360;
    value = obj->y;
    temp = gAltitudeStep;
    value = -value / temp;
    temp = obj->rate;
    value = (value << 2) + (int)obj;
    limit = (int *)(value + 0x368);
    if (temp < 0) temp += 0x1FFFF;
    value = *limit;
    if (value >= (temp >> 17)) {
        __asm__(""); /* FAKE(asm): preserve load and argument order */
        obj->state = 1;
        obj->shakeY = 0;
    }
}
