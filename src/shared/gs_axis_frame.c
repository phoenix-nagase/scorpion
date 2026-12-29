#include "types.h"

typedef struct {
    s16 m[3][3];
    int t[3];
} GsAxisMatrix;

void gsCrossProduct(int *, int *, int *);
void gsNormalizeVector(int *, int *);

void gsExtractAxisFrame(GsAxisMatrix *input, GsAxisMatrix *out) {
    GsAxisMatrix a;
    int minors[9];
    int first[4], second[4], cross[4], axis[4], third[4], other[4];
    int i, j, index, maximum;

    a.m[0][0] = input->m[0][0] - 4096;
    a.m[0][1] = input->m[0][1];
    a.m[0][2] = input->m[0][2];
    a.m[1][0] = input->m[1][0];
    a.m[1][1] = input->m[1][1] - 4096;
    a.m[1][2] = input->m[1][2];
    a.m[2][0] = input->m[2][0];
    a.m[2][1] = input->m[2][1];
    a.m[2][2] = input->m[2][2] - 4096;

    /* Preserve the original indices, including the repeated values at 3 and 6. */
    minors[0] = a.m[1][1] * a.m[2][2] - a.m[1][2] * a.m[2][1];
    minors[1] = a.m[1][0] * a.m[2][2] - a.m[0][2] * a.m[2][0];
    minors[2] = a.m[1][0] * a.m[2][1] - a.m[1][1] * a.m[2][0];
    minors[3] = a.m[0][1] * a.m[2][2] - a.m[0][2] * a.m[2][1];
    minors[4] = a.m[0][0] * a.m[2][2] - a.m[0][2] * a.m[2][0];
    minors[5] = a.m[0][0] * a.m[2][1] - a.m[0][1] * a.m[2][0];
    minors[6] = a.m[0][1] * a.m[2][2] - a.m[0][2] * a.m[2][1];
    minors[7] = a.m[0][0] * a.m[1][2] - a.m[0][2] * a.m[1][0];
    minors[8] = a.m[0][0] * a.m[1][1] - a.m[0][1] * a.m[1][0];

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (minors[i * 3 + j] < 0)
                minors[i * 3 + j] = -minors[i * 3 + j];
        }
    }
    index = 0;
    maximum = minors[0];
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (minors[i * 3 + j] > maximum) {
                index = i * 3 + j;
                maximum = minors[i * 3 + j];
            }
        }
    }

    switch (index) {
    case 6:
    case 7:
    case 8:
        first[0] = a.m[0][0];
        first[1] = a.m[0][1];
        first[2] = a.m[0][2];
        second[0] = a.m[1][0];
        second[1] = a.m[1][1];
        second[2] = a.m[1][2];
        break;
    case 3:
    case 4:
    case 5:
        first[0] = a.m[0][0];
        first[1] = a.m[0][1];
        first[2] = a.m[0][2];
        second[0] = a.m[2][0];
        second[1] = a.m[2][1];
        second[2] = a.m[2][2];
        break;
    case 0:
    case 1:
    case 2:
        first[0] = a.m[1][0];
        first[1] = a.m[1][1];
        first[2] = a.m[1][2];
        second[0] = a.m[2][0];
        second[1] = a.m[2][1];
        second[2] = a.m[2][2];
        break;
    }

    gsCrossProduct(first, second, cross);
    gsNormalizeVector(cross, axis);
    out->m[0][0] = axis[0];
    out->m[1][0] = axis[1];
    out->m[2][0] = axis[2];
    gsNormalizeVector(first, other);
    out->m[0][1] = other[0];
    out->m[1][1] = other[1];
    out->m[2][1] = other[2];
    gsCrossProduct(axis, other, cross);
    gsNormalizeVector(cross, third);
    out->m[0][2] = third[0];
    out->m[1][2] = third[1];
    out->m[2][2] = third[2];
}
