#include "types.h"

typedef struct {
    s16 m[3][3];
    int t[3];
} GsAxisMatrix;

extern GsAxisMatrix gGsIdentityMatrix;

void gsAxisRotation(GsAxisMatrix *out, s16 sine, s16 cosine, u8 axis) {
    *out = gGsIdentityMatrix;
    switch (axis) {
    case 'X':
    case 'x':
        out->m[1][1] = cosine;
        out->m[2][2] = cosine;
        out->m[1][2] = -sine;
        out->m[2][1] = sine;
        break;
    case 'Y':
    case 'y':
        out->m[0][0] = cosine;
        out->m[2][2] = cosine;
        out->m[0][2] = sine;
        out->m[2][0] = -sine;
        break;
    case 'Z':
    case 'z':
        out->m[0][0] = cosine;
        out->m[1][1] = cosine;
        out->m[0][1] = -sine;
        out->m[1][0] = sine;
        break;
    }
}
