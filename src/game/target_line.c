#include "types.h"

typedef struct { s16 x, y, z, pad; } ShortVector;
typedef struct { s32 x, y, z, pad; } Vector;
typedef struct { s16 m[3][3]; s32 t[3]; } Matrix;
extern Matrix gDropMatrix, gVelocityMatrix;
extern void SetTransMatrix(Matrix *), gsLoadRotation(Matrix *), RotTrans(ShortVector *, Vector *, int *);
extern Matrix *buildObjectRotation(ShortVector *, Matrix *);
extern char gPlayerFlights[];

void initTargetLine(Vector *dest) {
    ShortVector v;
    int flag;
    /* FAKE(asm): preserve the original register allocation */
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int offset __asm__("$4");
    register ShortVector *arg __asm__("$4");
    register Matrix *matrix __asm__("$5");
    register Vector *output __asm__("$16") = dest;

    SetTransMatrix(&gDropMatrix);
    offset = (int)gPlayerFlights + 0x8C;
    __asm__("" : "=r"(offset) : "0"(offset)); /* FAKE(asm): preserve load and argument order */
    value = *(int *)offset;
    temp = 360;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    v.x = value / temp;
    v.y = *(int *)(offset + 4) / temp;
    value = *(int *)(offset + 8) / temp;
    matrix = &gVelocityMatrix;
    arg = &v;
    __asm__("" : "=r"(matrix), "=r"(arg) : "0"(matrix), "1"(arg)); /* FAKE(asm): preserve load and argument order */
    v.z = value;
    buildObjectRotation(arg, matrix);
    gsLoadRotation(&gVelocityMatrix);
    v.x = -30;
    v.y = 60;
    v.z = 2048;
    RotTrans(&v, output, &flag);
}
