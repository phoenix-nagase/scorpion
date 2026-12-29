#include "rotation_types.h"

Matrix3 *makeMatrixYXZ(s16 *angles, Matrix3 *out) {
    int cx = rcos(angles[0]);
    int cy = rcos(angles[1]);
    int cz = rcos(angles[2]);
    int sx = rsin(angles[0]);
    int sy = rsin(angles[1]);
    int sz = rsin(angles[2]);

    out->m[0][0] = Q(cy, cz) + Q(Q(sy, sx), sz);
    out->m[1][0] = Q(sz, cx);
    out->m[2][0] = -Q(sy, cz) + Q(Q(cy, sx), sz);
    out->m[0][1] = -Q(cy, sz) + Q(Q(sy, sx), cz);
    out->m[1][1] = Q(cz, cx);
    out->m[2][1] = Q(sy, sz) + Q(Q(cy, sx), cz);
    out->m[0][2] = Q(sy, cx);
    out->m[1][2] = -sx;
    out->m[2][2] = Q(cy, cx);
    return out;
}

Matrix3 *rotateMatrixX(s16 angle, Matrix3 *out) {
    Matrix3 tmp;
    int c = rcos(angle);
    int s = rsin(angle);

    tmp.m[1][0] = (c * out->m[1][0] - s * out->m[2][0]) >> 12;
    tmp.m[1][1] = (c * out->m[1][1] - s * out->m[2][1]) >> 12;
    tmp.m[1][2] = (c * out->m[1][2] - s * out->m[2][2]) >> 12;
    out->m[2][0] = (s * out->m[1][0] + c * out->m[2][0]) >> 12;
    out->m[2][1] = (s * out->m[1][1] + c * out->m[2][1]) >> 12;
    out->m[2][2] = (s * out->m[1][2] + c * out->m[2][2]) >> 12;
    out->m[1][0] = tmp.m[1][0];
    out->m[1][1] = tmp.m[1][1];
    out->m[1][2] = tmp.m[1][2];
    return out;
}

Matrix3 *rotateMatrixY(s16 angle, Matrix3 *out) {
    Matrix3 tmp;
    int c = rcos(angle);
    int s = -rsin(angle);

    tmp.m[0][0] = (c * out->m[0][0] - s * out->m[2][0]) >> 12;
    tmp.m[0][1] = (c * out->m[0][1] - s * out->m[2][1]) >> 12;
    tmp.m[0][2] = (c * out->m[0][2] - s * out->m[2][2]) >> 12;
    out->m[2][0] = (s * out->m[0][0] + c * out->m[2][0]) >> 12;
    out->m[2][1] = (s * out->m[0][1] + c * out->m[2][1]) >> 12;
    out->m[2][2] = (s * out->m[0][2] + c * out->m[2][2]) >> 12;
    out->m[0][0] = tmp.m[0][0];
    out->m[0][1] = tmp.m[0][1];
    out->m[0][2] = tmp.m[0][2];
    return out;
}

Matrix3 *rotateMatrixZ(s16 angle, Matrix3 *out) {
    Matrix3 tmp;
    int c = rcos(angle);
    int s = rsin(angle);

    tmp.m[0][0] = (c * out->m[0][0] - s * out->m[1][0]) >> 12;
    tmp.m[0][1] = (c * out->m[0][1] - s * out->m[1][1]) >> 12;
    tmp.m[0][2] = (c * out->m[0][2] - s * out->m[1][2]) >> 12;
    out->m[1][0] = (s * out->m[0][0] + c * out->m[1][0]) >> 12;
    out->m[1][1] = (s * out->m[0][1] + c * out->m[1][1]) >> 12;
    out->m[1][2] = (s * out->m[0][2] + c * out->m[1][2]) >> 12;
    out->m[0][0] = tmp.m[0][0];
    out->m[0][1] = tmp.m[0][1];
    out->m[0][2] = tmp.m[0][2];
    return out;
}
