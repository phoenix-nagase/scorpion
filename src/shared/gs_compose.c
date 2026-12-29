#include "types.h"

typedef struct {
    s16 m[3][3];
    int t[3];
} GsAxisMatrix;

typedef struct GsCoord {
    int flags;
    GsAxisMatrix local, world;
    void *params;
    struct GsCoord *parent, *child;
} GsCoord;

typedef struct {
    int scale[4];
    s16 rotation[3];
    int translation[3];
} GsParams;

extern GsAxisMatrix gGsIdentityMatrix, gGsLightTransform;
extern char gGsRotationFormat[], gGsTranslationFormat[];
int bootPrintf(const char *, ...);
void gsLoadRotation(GsAxisMatrix *);
void SetTransMatrix(GsAxisMatrix *);
void gsPushMatrix(void);
void gsPostMultiplyMatrix(GsAxisMatrix *, GsAxisMatrix *);
void gsPopMatrix(void);
void gsSetLightMatrix(GsAxisMatrix *);
GsAxisMatrix *gsPreMultiplyMatrix(GsAxisMatrix *, GsAxisMatrix *);
void gsRotateVector(GsAxisMatrix *, int *, int *);
void gsMultiplyMatrix(GsAxisMatrix *, GsAxisMatrix *, GsAxisMatrix *);

void gsInitCoordinate(GsCoord *parent, GsCoord *coord) {
    coord->local = gGsIdentityMatrix;
    coord->parent = parent;
    coord->flags = 0;
    if (parent && parent != (GsCoord *)1) {
        coord->parent->child = coord;
    }
}

void gsInitParameters(GsParams *params) {
    params->rotation[0] = params->rotation[1] = params->rotation[2] = 0;
    params->scale[0] = params->scale[1] = params->scale[2] = 4096;
    params->translation[0] = params->translation[1] = params->translation[2] = 0;
}

void gsSetTransform(GsAxisMatrix *matrix) {
    gsLoadRotation(matrix);
    SetTransMatrix(matrix);
}

void gsTransformLight(GsAxisMatrix *matrix) {
    GsAxisMatrix light = gGsLightTransform;

    gsPushMatrix();
    gsPostMultiplyMatrix(&light, matrix);
    gsPopMatrix();
    gsSetLightMatrix(&light);
}

void gsTransformLightInPlace(GsAxisMatrix *matrix) {
    gsSetLightMatrix(gsPreMultiplyMatrix(&gGsLightTransform, matrix));
}

void gsCompose(GsAxisMatrix *a, GsAxisMatrix *b, GsAxisMatrix *out) {
    gsRotateVector(a, b->t, out->t);
    gsMultiplyMatrix(a, b, out);
    out->t[0] += a->t[0];
    out->t[1] += a->t[1];
    out->t[2] += a->t[2];
}

void gsComposeRight(GsAxisMatrix *a, GsAxisMatrix *b) {
    int t[4];

    gsRotateVector(a, b->t, t);
    gsPreMultiplyMatrix(a, b);
    b->t[0] = t[0] + a->t[0];
    b->t[1] = t[1] + a->t[1];
    b->t[2] = t[2] + a->t[2];
}

void gsComposeLeft(GsAxisMatrix *a, GsAxisMatrix *b) {
    int t[4];

    gsRotateVector(a, b->t, t);
    gsPostMultiplyMatrix(a, b);
    a->t[0] = t[0] + a->t[0];
    a->t[1] = t[1] + a->t[1];
    a->t[2] = t[2] + a->t[2];
}

void gsPrintRotation(GsAxisMatrix *m) {
    bootPrintf(gGsRotationFormat,
               m->m[0][0], m->m[0][1], m->m[0][2],
               m->m[1][0], m->m[1][1], m->m[1][2],
               m->m[2][0], m->m[2][1], m->m[2][2]);
}

void gsPrintTranslation(GsAxisMatrix *m) {
    bootPrintf(gGsTranslationFormat, m->t[0], m->t[1], m->t[2]);
}
