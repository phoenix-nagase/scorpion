#include "types.h"

typedef struct {
    s16 m[3][3];
    int t[3];
} GsAxisMatrix;


int gsNearIdentity(GsAxisMatrix *matrix) {
    int difference[3][3];
    int i, j, sum;

    difference[0][0] = matrix->m[0][0] - 4096;
    difference[0][1] = matrix->m[0][1];
    difference[0][2] = matrix->m[0][2];
    difference[1][0] = matrix->m[1][0];
    difference[1][1] = matrix->m[1][1] - 4096;
    difference[1][2] = matrix->m[1][2];
    difference[2][0] = matrix->m[2][0];
    difference[2][1] = matrix->m[2][1];
    difference[2][2] = matrix->m[2][2] - 4096;

    sum = 0;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (difference[i][j] < 0)
                difference[i][j] = -difference[i][j];
            sum += difference[i][j];
        }
    }
    return sum < 20;
}
