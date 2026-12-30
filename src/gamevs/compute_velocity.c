#include "types.h"

typedef struct { s16 x, y, z, pad; } ShortVector;
typedef struct { s32 x, y, z, pad; } Vector;
typedef struct { s16 m[3][3]; s32 t[3]; } Matrix;
typedef struct {
    u8 pad00[0x10];
    int speed;
    u8 pad14[0x20];
    Vector velocity;
    Vector angles;
} Flight;

extern Matrix gVelocityMatrix;
extern Matrix gDropMatrix;
extern Matrix *buildObjectRotation(ShortVector *, Matrix *);
extern void gsLoadRotation(Matrix *);
extern void SetTransMatrix(Matrix *);
extern void RotTrans(ShortVector *, Vector *, int *);

void computeVelocity(Flight *f) {
    ShortVector v;
    int flag;
    /* FAKE(asm): preserve the saved vector pointer and angle registers */
    register int angle __asm__("$2") = f->angles.x;
    register int divisor __asm__("$3");
    register Matrix *mat __asm__("$5");
    register ShortVector *vec __asm__("$4");
    __asm__(""); /* FAKE(asm): retain the angle load before the divisor */
    divisor = 360;
    __asm__("" : "=r"(divisor) : "0"(divisor)); /* FAKE(asm): retain hardware division */

    v.x = angle / divisor;
    v.y = f->angles.y / divisor;
    angle = f->angles.z / divisor;
    mat = &gVelocityMatrix;
    vec = &v;
    __asm__("" : "=r"(mat), "=r"(vec) : "0"(mat), "1"(vec)); /* FAKE(asm): preserve argument order */
    v.z = angle;
    buildObjectRotation(vec, mat);
    gsLoadRotation(&gVelocityMatrix);
    SetTransMatrix(&gDropMatrix);
    v.x = v.y = 0;
    vec = &v;
    v.z = f->speed / 64;
    __asm__(""); /* FAKE(asm): set the speed component before the call arguments */
    RotTrans(vec, &f->velocity, &flag);
    f->velocity.x <<= 6;
    f->velocity.y <<= 6;
    f->velocity.z <<= 6;
}
