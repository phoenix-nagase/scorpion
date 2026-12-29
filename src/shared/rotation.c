#include "types.h"

int rcos(int);
int rsin(int);

typedef struct {
    s16 m[3][3];
    int t[3];
} RotationMatrix;

RotationMatrix *RotMatrix(s16 *angles, RotationMatrix *out) {
    int cx = rcos(angles[0]);
    int cy = rcos(angles[1]);
    int cz = rcos(angles[2]);
    int sx = rsin(angles[0]);
    int sy = rsin(angles[1]);
    int sz = rsin(angles[2]);

    out->m[0][0] = cz * cy >> 12;
    out->m[1][0] = (sz * cx >> 12) - (((cz * -sy >> 12) * sx) >> 12);
    out->m[2][0] = (sz * sx >> 12) + (((cz * -sy >> 12) * cx) >> 12);
    out->m[0][1] = -(sz * cy) >> 12;
    out->m[1][1] = (cz * cx >> 12) + (((sz * -sy >> 12) * sx) >> 12);
    out->m[2][1] = (cz * sx >> 12) - (((sz * -sy >> 12) * cx) >> 12);
    out->m[0][2] = sy;
    out->m[1][2] = -(cy * sx) >> 12;
    out->m[2][2] = cy * cx >> 12;
    return out;
}
