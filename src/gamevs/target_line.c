#include "types.h"

typedef struct { s16 x, y, z, pad; } ShortVector;
typedef struct { s32 x, y, z, pad; } Vector;
typedef struct { s16 m[3][3]; s32 t[3]; } Matrix;
extern Matrix gDropMatrix, gVelocityMatrix;
extern void SetTransMatrix(Matrix *), gsLoadRotation(Matrix *), RotTrans(ShortVector *, Vector *, int *);
extern Matrix *buildObjectRotation(ShortVector *, Matrix *);
extern char gPlayerFlights[];

void initTargetLine(int slot, Vector *dest) {
    ShortVector v;
    int flag;
    /* FAKE(asm): preserve the original register allocation */
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int offset __asm__("$4");
    register ShortVector *arg __asm__("$4");
    register Matrix *matrix __asm__("$5");
    register int player __asm__("$16") = slot;
    register Vector *output __asm__("$17");

    __asm__("" : "=r"(player) : "0"(player)); /* FAKE(asm): preserve load and argument order */
    output = dest;
    SetTransMatrix(&gDropMatrix);
    temp = player * 968;
    value = *(int *)(gPlayerFlights + temp + 0x8C);
    offset = 360;
    __asm__("" : "=r"(offset) : "0"(offset)); /* FAKE(asm): preserve load and argument order */
    v.x = value / offset;
    v.y = *(int *)(gPlayerFlights + temp + 0x90) / offset;
    value = *(int *)(gPlayerFlights + temp + 0x94) / offset;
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
