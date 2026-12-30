#include "types.h"

typedef struct { s16 x, y, z, pad; } ShortVector;
typedef struct { s32 x, y, z, pad; } Vector;
typedef struct { s16 m[3][3]; s32 t[3]; } Matrix;
extern Matrix gDropMatrix, gVelocityMatrix;
extern void SetTransMatrix(Matrix *), gsLoadRotation(Matrix *);
extern Matrix *buildObjectRotation(ShortVector *, Matrix *);
extern void RotTrans(ShortVector *, Vector *, int *);
extern void gsTransposeMatrix(Matrix *, Matrix *);
extern int gViewRotation[], gPlayerPitchRate, gPlayerYawRate, gPlayerRollRate;
extern char gModelViewParent[], gPlayerCoordinates[];
extern int gPlayerModelLink, gControllerLayout, *gPlayerModels;
extern void *gAimTable;
extern Vector gModelLight;
extern Matrix gPlayerMatrix;
extern void gsSetParallelLight(int, Vector *), GsSetLightMode(int);
extern void GsSetView2(void *), TransMatrix(Matrix *, Vector *);
extern void GsLinkObject4(void *, void *, int);
extern void gsGetWorldTransform(void *, Matrix *), gsTransformLight(Matrix *);
extern void gsGetScreenTransform(void *, Matrix *), gsSetTransform(Matrix *);
extern void GsSortObject4(void *, void *, int, Matrix *);

#define SCRATCH ((Matrix *)0x1F800000)

void drawPlayerModel(void) {
    ShortVector v;
    Vector view;
    Matrix m;
    int flag;
    /* FAKE(asm): preserve the original register allocation */
    register int base __asm__("$16");
    register int value __asm__("$2");
    register int temp __asm__("$3");
    register int a __asm__("$4");
    register int b __asm__("$5");
    register Vector *light __asm__("$5");

    a = (int)gViewRotation;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    value = ((int *)a)[0];
    temp = 360;
    __asm__("" : "=r"(temp) : "0"(temp)); /* FAKE(asm): preserve load and argument order */
    v.x = value / temp;
    v.y = ((int *)a)[1] / temp;
    value = ((int *)a)[2] / temp;
    base = (int)&m;
    b = base;
    a = (int)&v;
    __asm__("" : "=r"(a), "=r"(b) : "0"(a), "1"(b)); /* FAKE(asm): preserve load and argument order */
    v.z = value;
    buildObjectRotation((ShortVector *)a, (Matrix *)b);
    gsTransposeMatrix((Matrix *)base, &gVelocityMatrix);
    gsLoadRotation(&gVelocityMatrix);
    SetTransMatrix(&gDropMatrix);
    v.y = 80;
    v.x = 80;
    v.z = 100;
    RotTrans(&v, &view, &flag);
    value = view.x;
    light = &gModelLight;
    __asm__("" : "=r"(light) : "0"(light)); /* FAKE(asm): preserve load and argument order */
    light->x = value;
    light->y = view.y;
    value = view.z;
    a = 0;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    light->z = value;
    gsSetParallelLight(a, light);
    GsSetLightMode(0);
    a = (int)gModelViewParent;
    __asm__("" : "=r"(a) : "0"(a)); /* FAKE(asm): preserve load and argument order */
    *(int *)a = 0;
    GsSetView2((void *)(a - 32));
    if (gControllerLayout) {
        value = gPlayerPitchRate;
        if (value < 0) value += 127;
        v.x = value >> 7;
        value = gPlayerYawRate;
        if (value < 0) value += 15;
        v.y = value >> 4;
        value = gPlayerRollRate;
        if (value < 0) value += 127;
        value >>= 7;
    } else {
        value = gPlayerYawRate;
        v.y = 0;
        v.x = 0;
        if (value < 0) value += 15;
        temp = gPlayerRollRate;
        value >>= 4;
        if (temp < 0) temp += 127;
        value += temp >> 7;
    }
    v.z = value;
    view.x = 0;
    view.y = 52;
    view.z = 320;
    buildObjectRotation(&v, &gPlayerMatrix);
    TransMatrix(&gPlayerMatrix, &view);
    value = gPlayerModels[1];
    b = (int)&gPlayerModelLink;
    __asm__("" : "=r"(b) : "0"(b)); /* FAKE(asm): preserve load and argument order */
    a = value + 12;
    value = *(int *)b;
    if (value != a) {
        __asm__(""); /* FAKE(asm): preserve load and argument order */
        *(int *)b = a;
        GsLinkObject4((void *)a, (void *)(b + 208), 0);
    }
    base = (int)gPlayerCoordinates;
    __asm__("" : "=r"(base) : "0"(base)); /* FAKE(asm): preserve load and argument order */
    *(int *)base = 0;
    gsGetWorldTransform((void *)base, SCRATCH);
    gsTransformLight(SCRATCH);
    gsGetScreenTransform((void *)base, SCRATCH);
    gsSetTransform(SCRATCH);
    GsSortObject4((void *)(base + 80), gAimTable, 3, SCRATCH);
    light = &gModelLight;
    __asm__("" : "=r"(light) : "0"(light)); /* FAKE(asm): preserve load and argument order */
    light->y = 80;
    light->x = 80;
    light->z = 100;
    gsSetParallelLight(0, light);
    GsSetLightMode(0);
}
