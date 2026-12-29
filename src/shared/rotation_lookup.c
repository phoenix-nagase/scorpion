#define rcos lookupCosQ12
#define rsin lookupSinQ12
#include "rotation_zyx.h"

Matrix3 *makeMatrixXYZ(s16 *angles, Matrix3 *out) {
    int cx = lookupCosQ12(angles[0]);
    int cy = lookupCosQ12(angles[1]);
    int cz = lookupCosQ12(angles[2]);
    int sx = lookupSinQ12(angles[0]);
    int sy = lookupSinQ12(angles[1]);
    int sz = lookupSinQ12(angles[2]);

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

#include "rotation_axes.h"
