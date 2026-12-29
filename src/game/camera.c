#include "types.h"

typedef struct { s16 x, y, z, pad; } ShortVector;
typedef struct { s32 x, y, z, pad; } Vector;
typedef struct { s16 m[3][3]; s32 t[3]; } Matrix;
typedef struct { Matrix matrix; void *parent; } View;

extern View gCameraView;
extern char gCameraParent;
extern void GsSetProjection(int);
extern Matrix *buildViewRotation(ShortVector *, Matrix *);
extern Matrix *TransMatrix(Matrix *, Vector *);
extern void GsSetView2(View *);
extern void setViewScale(int);
extern void setViewOffset(int);

void initView(void) {
    Vector translation;
    ShortVector rotation;

    GsSetProjection(384);
    translation.x = translation.y = translation.z = 0;
    rotation.x = rotation.y = rotation.z = 0;
    buildViewRotation(&rotation, &gCameraView.matrix);
    TransMatrix(&gCameraView.matrix, &translation);
    gCameraView.parent = &gCameraParent;
    GsSetView2(&gCameraView);
    setViewScale(0x10000);
    setViewOffset(0);
}
