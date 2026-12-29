#include "types.h"

typedef struct {
    s16 m[3][3];
    int t[3];
} GsAxisMatrix;

int lookupCosQ12(int);
int lookupSinQ12(int);
void gsPostMultiplyMatrix(GsAxisMatrix *, GsAxisMatrix *);

void gsApplyRotationX(GsAxisMatrix *matrix, int angle) {
    GsAxisMatrix rot;
    int phase = angle / 360;
    s16 c = lookupCosQ12(phase);
    s16 s = lookupSinQ12(phase);

    if (angle) {
        rot.m[0][0] = 4096;
        rot.m[0][1] = 0;
        rot.m[0][2] = 0;
        rot.m[1][0] = 0;
        rot.m[1][1] = c;
        rot.m[1][2] = -s;
        rot.m[2][0] = 0;
        rot.m[2][1] = s;
        rot.m[2][2] = c;
        rot.t[0] = 0;
        rot.t[1] = 0;
        rot.t[2] = 0;
        gsPostMultiplyMatrix(matrix, &rot);
    }
}

void gsApplyRotationY(GsAxisMatrix *matrix, int angle) {
    GsAxisMatrix rot;
    int phase = angle / 360;
    s16 c = lookupCosQ12(phase);
    s16 s = lookupSinQ12(phase);

    if (angle) {
        rot.m[0][0] = c;
        rot.m[0][1] = 0;
        rot.m[0][2] = s;
        rot.m[1][0] = 0;
        rot.m[1][1] = 4096;
        rot.m[1][2] = 0;
        rot.m[2][0] = -s;
        rot.m[2][1] = 0;
        rot.m[2][2] = c;
        rot.t[0] = 0;
        rot.t[1] = 0;
        rot.t[2] = 0;
        gsPostMultiplyMatrix(matrix, &rot);
    }
}

void gsApplyRotationZ(GsAxisMatrix *matrix, int angle) {
    GsAxisMatrix rot;
    int phase = angle / 360;
    s16 c = lookupCosQ12(phase);
    s16 s = lookupSinQ12(phase);

    if (angle) {
        rot.m[0][0] = c;
        rot.m[0][1] = -s;
        rot.m[0][2] = 0;
        rot.m[1][0] = s;
        rot.m[1][1] = c;
        rot.m[1][2] = 0;
        rot.m[2][0] = 0;
        rot.m[2][1] = 0;
        rot.m[2][2] = 4096;
        rot.t[0] = 0;
        rot.t[1] = 0;
        rot.t[2] = 0;
        gsPostMultiplyMatrix(matrix, &rot);
    }
}

int gsScaleAxes(GsAxisMatrix *matrix, s16 x, s16 y, s16 z) {
    int changed = 0;

    if (x != 4096) {
        matrix->m[0][0] = matrix->m[0][0] * x >> 12;
        matrix->m[1][0] = matrix->m[1][0] * x >> 12;
        matrix->m[2][0] = matrix->m[2][0] * x >> 12;
        changed = 1;
    }

    if (y != 4096) {
        matrix->m[0][1] = matrix->m[0][1] * y >> 12;
        matrix->m[1][1] = matrix->m[1][1] * y >> 12;
        matrix->m[2][1] = matrix->m[2][1] * y >> 12;
        changed = 1;
    }

    if (z != 4096) {
        matrix->m[0][2] = matrix->m[0][2] * z >> 12;
        matrix->m[1][2] = matrix->m[1][2] * z >> 12;
        matrix->m[2][2] = matrix->m[2][2] * z >> 12;
        changed = 1;
    }
    return changed;
}
