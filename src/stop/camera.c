#include "types.h"

typedef struct {
    int x, y, z, pad;
} ViewPoint;

typedef struct {
    s16 x, y, z, pad;
} ViewAngle;

typedef struct {
    ViewPoint eye, center;
    int roll, unknown24, depth, unknown2C;
    short distance, unknown32;
    ViewPoint translate;
    ViewAngle angle;
    int view[8];
} MenuCamera;

typedef struct {
    int x, y, z;
    u8 r, g, b, pad;
} MenuLight;

extern MenuCamera gMenuCamera;
extern MenuLight gMenuLights[];
extern void GsSetProjection(int);
extern int gsSetView(void *);
extern void func_8002E02C(int);
extern void TransMatrix(int *, ViewPoint *);
extern void SetTransMatrix(int *);
extern void buildViewRotation(ViewAngle *, int *);
extern void gsLoadRotation(int *);
extern void gsSetParallelLight(int, MenuLight *);
extern void scaleMissionColor(int, int, int);
extern void GsSetLightMode(int);

void initMenuCamera(void) {
    ViewPoint origin;
    ViewAngle rotation;
    int matrix[8];
    MenuCamera *p;
    GsSetProjection(1000);
    p = &gMenuCamera;
    __asm__("" : "=r"(p) : "0"(p)); /* FAKE(asm): keep camera pointer live */
    p->eye.x = 0;
    p->eye.y = -200;
    p->eye.z = 0;
    p->center.x = 0;
    p->center.y = -200;
    p->center.z = 1000;
    p->roll = 0;
    p->depth = p->distance;
    p->translate.x = p->translate.y = p->translate.z = 0;
    p->angle.x = p->angle.y = p->angle.z = 0;
    p->view[0] = 0;
    p->view[1] = -200;
    p->view[2] = 0;
    p->view[3] = 0;
    p->view[4] = -200;
    p->view[5] = 1000;
    p->view[6] = 0;
    p->view[7] = 0;
    gsSetView(p->view);
    func_8002E02C(100);
    origin.x = 0;
    origin.y = 0;
    origin.z = 0;
    TransMatrix(matrix, &origin);
    SetTransMatrix(matrix);
    rotation.x = rotation.y = rotation.z = 0;
    buildViewRotation(&rotation, matrix);
    gsLoadRotation(matrix);
}

void initMenuLights(void) {
    gMenuLights[0].x = 100;
    gMenuLights[0].y = 100;
    gMenuLights[0].z = 100;
    gMenuLights[0].r = 208;
    gMenuLights[0].g = 208;
    gMenuLights[0].b = 208;
    gsSetParallelLight(0, &gMenuLights[0]);
    gMenuLights[1].x = 100;
    gMenuLights[1].y = 100;
    gMenuLights[1].z = 100;
    gMenuLights[1].r = 0;
    gMenuLights[1].g = 0;
    gMenuLights[1].b = 0;
    gsSetParallelLight(1, &gMenuLights[1]);
    gMenuLights[2].x = 100;
    gMenuLights[2].y = 100;
    gMenuLights[2].z = 100;
    gMenuLights[2].r = 0;
    gMenuLights[2].g = 0;
    gMenuLights[2].b = 0;
    gsSetParallelLight(2, &gMenuLights[2]);
    scaleMissionColor(2048, 2048, 2048);
    GsSetLightMode(0);
}
