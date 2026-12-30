#include "scene.h"

typedef struct { int x, y, z, pad; } InitialPosition;
typedef struct { short x, y, z, pad; } InitialAngles;
typedef struct { int v[8]; } InitialMatrix;
typedef struct { InitialPosition pos, scale; InitialAngles rotation; int coord[20]; } InitialTransform;
typedef struct {
    int transform;
    InitialMatrix view;
    void *coord;
    short x, y, w, h;
    int farPlane, nearPlane, projection;
    SelectionOT *tables[2];
} InitialView;
extern InitialTransform gSelectionTransforms[];
extern InitialView gSelectionViews[];
extern InitialPosition gSelectionInitialPosition, gSelectionInitialScale;
extern InitialAngles gSelectionInitialRotation;
extern InitialMatrix gGsIdentityMatrix;
short gSelectionOffset;
extern short gSelectionOffsetY, gSelectionViewportWidth, gSelectionViewportHeight;
extern void gsInitCoordinate(int *, int), GsSetProjection(int), setViewOffset(int);

void initSelectionView(void) {
    InitialPosition pos = gSelectionInitialPosition;
    InitialAngles rotation = gSelectionInitialRotation;
    InitialPosition scale = gSelectionInitialScale;
    unsigned i;
    for (i = 0; i < 2; i++) {
        gSelectionTransforms[i].pos = pos;
        gSelectionTransforms[i].scale = scale;
        gSelectionTransforms[i].rotation = rotation;
        gsInitCoordinate(gSelectionTransforms[i].coord, 0);
    }
    for (i = 0; i < 2; i++) {
        gSelectionViews[i].transform = 0;
        gSelectionViews[i].view = gGsIdentityMatrix;
        gSelectionViews[i].coord = 0;
        gSelectionViews[i].x = 0;
        gSelectionViews[i].y = 0;
        gSelectionViews[i].w = 640;
        gSelectionViews[i].h = 480;
        gSelectionViews[i].projection = 720;
        gSelectionViews[i].nearPlane = 0;
        gSelectionViews[i].farPlane = 0x7fffffff;
    }
    gSelectionViews[0].tables[0] = &gSelectionTableA[0];
    gSelectionViews[1].tables[0] = &gSelectionTableB[0];
    gSelectionViews[0].tables[1] = &gSelectionTableA[1];
    gSelectionViews[1].tables[1] = &gSelectionTableB[1];
    GsSetProjection(gSelectionViews[0].projection);
    setViewOffset(gSelectionViews[0].nearPlane);
    gSelectionViewportWidth = 640;
    gSelectionOffset = 0;
    gSelectionOffsetY = 0;
    gSelectionViewportHeight = 480;
}
