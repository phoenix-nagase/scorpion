#include "types.h"

typedef struct { s16 x, y, z, pad; } ShortVector;
typedef struct { s32 x, y, z, pad; } Vector;
typedef struct { s16 m[3][3]; s32 t[3]; } Matrix;
typedef struct { int x, y, z; } AimPoint;
typedef struct { int pitch, yaw; } AimAngles;
typedef struct { AimPoint position; int fieldC, speed, pitch, yaw, roll; } AimSource;

extern Matrix gDropMatrix;
extern Matrix *buildViewRotation(ShortVector *, Matrix *);
extern void gsLoadRotation(Matrix *);
extern void SetTransMatrix(Matrix *);
extern void RotTrans(ShortVector *, Vector *, int *);
extern int gsLengthRoot(int);
extern int atanQ12(int);

int getRelativeAngle(AimSource *src, AimPoint *target) {
    Vector view;
    ShortVector v;
    volatile int pad[2]; /* FAKE(pad): keep the matrix at the original stack offset */
    Matrix matrix;
    int flag;
    /* FAKE(asm): retain the point, coordinate and GTE argument registers */
    register AimSource *origin __asm__("$19") = src;
    register AimPoint *point __asm__("$17");
    register Matrix *m __asm__("$16");
    register int x __asm__("$16");
    register int y __asm__("$18");
    register int z __asm__("$17");
    register int tmp __asm__("$2");
    register int divisor __asm__("$3");
    register int sum __asm__("$4");
    register Matrix *matrixArg __asm__("$5");
    register ShortVector *vectorArg __asm__("$4");
    int length;
    __asm__("" : "=r"(origin) : "0"(origin)); /* FAKE(asm): retain the origin pointer across calls */

    v.z = 0;
    tmp = origin->pitch;
    divisor = 360;
    __asm__("" : "=r"(divisor) : "0"(divisor)); /* FAKE(asm): retain hardware division */
    v.x = -(tmp / divisor);
    tmp = origin->yaw / divisor;
    point = target;
    __asm__("" : "=r"(point) : "0"(point)); /* FAKE(asm): retain the point pointer across calls */
    m = &matrix;
    matrixArg = m;
    vectorArg = &v;
    /* FAKE(asm): pass the matrix before negating the yaw */
    __asm__("" : "=r"(matrixArg), "=r"(vectorArg) : "0"(matrixArg), "1"(vectorArg));
    v.y = -tmp;
    buildViewRotation(vectorArg, matrixArg);
    gsLoadRotation(m);
    SetTransMatrix(&gDropMatrix);
    divisor = origin->position.x;
    tmp = point->x;
    x = divisor - tmp;
    if (x < 0) x += 8191;
    divisor = origin->position.y;
    tmp = point->y;
    y = divisor - tmp;
    x >>= 13;
    if (y < 0) y += 8191;
    divisor = origin->position.z;
    tmp = point->z;
    z = divisor - tmp;
    y >>= 13;
    if (z < 0) z += 8191;
    z >>= 13;
    if (__builtin_abs(x) + __builtin_abs(y) + __builtin_abs(z) >= 0xB000) {
        length = 0x100000;
    } else {
        sum = x * x;
        __asm__("nop\n\tnop"); /* FAKE(asm): preserve both padding slots after mflo */
        tmp = y * y;
        __asm__("nop\n\tnop"); /* FAKE(asm): preserve both padding slots after mflo */
        sum += tmp;
        tmp = z * z;
        __asm__("nop\n\tnop"); /* FAKE(asm): preserve both padding slots after mflo */
        length = gsLengthRoot(sum + tmp) * 2;
    }
    if (length > 0x7FFF) {
        tmp = x >> 8;
        v.x = tmp;
        tmp = y >> 8;
        v.y = tmp;
        tmp = z >> 8;
        v.z = tmp;
    } else {
        v.x = x;
        v.y = y;
        v.z = z;
    }
    RotTrans(&v, &view, &flag);
    tmp = view.x;
    y = view.y;
    x = -tmp;
    if (!x) x = 1;
    tmp = atanQ12((y << 12) / x);
    divisor = origin->roll;
    sum = -tmp;
    tmp = 360;
    __asm__("" : "=r"(tmp) : "0"(tmp)); /* FAKE(asm): retain hardware division */
    divisor /= tmp;
    if (divisor >= 2048) divisor -= 4096;
    sum -= divisor;
    if (x < 0) {
        if (y < 0) sum -= 2048;
        else sum += 2048;
    }
    return sum;
}
