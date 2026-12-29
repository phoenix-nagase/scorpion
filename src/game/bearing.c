#include "types.h"

typedef struct { s16 x, y, z, pad; } ShortVector;
typedef struct { s32 x, y, z, pad; } Vector;
typedef struct { s16 m[3][3]; s32 t[3]; } Matrix;
typedef struct { int x, y, z; } AimPoint;
typedef struct { AimPoint position; int fieldC, speed, pitch, yaw, roll; } AimSource;

extern Matrix gDropMatrix;
extern Matrix *buildViewRotation(ShortVector *, Matrix *);
extern void gsLoadRotation(Matrix *);
extern void SetTransMatrix(Matrix *);
extern void RotTrans(ShortVector *, Vector *, int *);
extern int atanQ12(int);

void getBearing(AimSource *src, AimPoint *target, int *result) {
    Vector view;
    ShortVector v;
    Matrix matrix;
    int flag;
    /* FAKE(asm): preserve the original register allocation */
    register AimSource *origin __asm__("$18") = src;
    register AimPoint *point __asm__("$17");
    register int *out __asm__("$19");
    register Matrix *m __asm__("$16");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int other __asm__("$4");
    register int distance __asm__("$5");
    register Matrix *matrixArg __asm__("$5");
    register ShortVector *vectorArg __asm__("$4");
    __asm__("" : "=r"(origin) : "0"(origin)); /* FAKE(asm): preserve load and argument order */

    v.z = 0;
    value = origin->pitch;
    temp = 360;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    v.x = -(value / temp);
    value = origin->yaw / temp;
    point = target;
    out = result;
    __asm__("" : "=r"(point), "=r"(out) : "0"(point), "1"(out)); /* FAKE(asm): preserve load and argument order */
    m = &matrix;
    matrixArg = m;
    vectorArg = &v;
    __asm__("" : "=r"(matrixArg), "=r"(vectorArg) : "0"(matrixArg), "1"(vectorArg)); /* FAKE(asm): preserve load and argument order */
    v.y = -value;
    buildViewRotation(vectorArg, matrixArg);
    gsLoadRotation(m);
    SetTransMatrix(&gDropMatrix);
    distance = origin->position.x;
    value = point->x;
    distance -= value;
    distance >>= 12;
    view.x = distance;
    temp = origin->position.y;
    value = point->y;
    distance = __builtin_abs(distance);
    temp -= value;
    temp >>= 12;
    view.y = temp;
    value = origin->position.z;
    other = point->z;
    temp = __builtin_abs(temp);
    distance += temp;
    value -= other;
    value >>= 12;
    view.z = value;
    value = __builtin_abs(value);
    distance += value;
    if (distance < 0xB000) {
        v.x = view.x;
        v.y = view.y;
        v.z = view.z;
    } else {
        v.x = view.x >> 8;
        v.y = view.y >> 8;
        v.z = view.z >> 8;
    }
    RotTrans(&v, &view, &flag);
    value = origin->pitch;
    if ((unsigned)(value - 0x5A000) < 0xB4000) view.y = -view.y;
    else view.x = -view.x;
    if (!view.x) view.x = 1;
    other = view.y;
    value = view.x;
    temp = -atanQ12((other << 12) / value);
    *out = temp;
    __asm__("" : : : "memory"); /* FAKE(asm): reload object fields */
    if (view.x < 0) {
        if (view.y < 0) value = temp + 2048;
        else value = *out - 2048;
        *out = value;
    }
}
