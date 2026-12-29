#include "rotation_types.h"

Matrix3 *makeMatrixZYX(s16 *angles, Matrix3 *out) {
    int cx = rcos(angles[0]);
    int cy = rcos(angles[1]);
    int cz = rcos(angles[2]);
    int sx = rsin(angles[0]);
    int sy = rsin(angles[1]);
    int sz = rsin(angles[2]);

    out->m[0][0] = Q(cy, cz);
    out->m[0][1] = Q(Q(sx, sy), cz) - Q(sz, cx);
    out->m[0][2] = Q(Q(sy, cx), cz) + Q(sx, sz);
    out->m[1][0] = Q(sz, cy);
    out->m[1][1] = Q(Q(sx, sy), sz) + Q(cx, cz);
    out->m[1][2] = Q(Q(sy, cx), sz) - Q(sx, cz);
    out->m[2][0] = -sy;
    out->m[2][1] = Q(sx, cy);
    out->m[2][2] = Q(cx, cy);
    return out;
}
