#include "types.h"

typedef struct {
    s16 m[3][3];
    int t[3];
} GsAxisMatrix;

void gsRotateVector(GsAxisMatrix *, int *, int *);
void gsPostMultiplyMatrix(GsAxisMatrix *, GsAxisMatrix *);

typedef struct {
    int flags;
    GsAxisMatrix local;
} GsViewObject;

extern GsAxisMatrix gGsObjectView, gGsViewMatrix;

void gsPrepareView(GsViewObject *obj) {
    int t[4];

    if (obj->flags & 0x20000000) {
        gGsObjectView = obj->local;
        gGsObjectView.t[0] = obj->local.t[0];
        gGsObjectView.t[1] = obj->local.t[1];
        gGsObjectView.t[2] = obj->local.t[2];
    } else {
        gGsObjectView = gGsViewMatrix;
        gsPostMultiplyMatrix(&gGsObjectView, &obj->local);
        gsRotateVector(&gGsViewMatrix, obj->local.t, t);
        gGsObjectView.t[0] = t[0] + gGsViewMatrix.t[0];
        gGsObjectView.t[1] = t[1] + gGsViewMatrix.t[1];
        gGsObjectView.t[2] = t[2] + gGsViewMatrix.t[2];
    }
}
