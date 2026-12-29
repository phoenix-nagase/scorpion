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

extern GsCoord *gGsCoordPath[];
extern GsAxisMatrix gGsViewMatrix;
void gsComposeLeft(GsAxisMatrix *, GsAxisMatrix *);
void gsComposeRight(GsAxisMatrix *, GsAxisMatrix *);

typedef struct {
    GsAxisMatrix view;
    GsCoord *parent;
} GsView2;

void gsGetWorldTransform(GsCoord *, GsAxisMatrix *);
void gsTransposeMatrix(GsAxisMatrix *, GsAxisMatrix *);
void gsRotateVector(GsAxisMatrix *, int *, int *);

int GsSetView2(GsView2 *view) {
    GsAxisMatrix parent, inverse;
    int t[4];

    gGsViewMatrix = view->view;
    if (view->parent) {
        gsGetWorldTransform(view->parent, &parent);
        gsTransposeMatrix(&parent, &inverse);
        gsRotateVector(&inverse, parent.t, t);
        inverse.t[0] = -t[0];
        inverse.t[1] = -t[1];
        inverse.t[2] = -t[2];
        gsComposeRight(&gGsViewMatrix, &inverse);
        gGsViewMatrix = inverse;
    }
    return 0;
}
