#include "selection_view.h"

extern SelectionTransform gSelectionTransforms[];
extern SelectionMatrix gGsIdentityMatrix;
extern void buildViewRotation(short *, SelectionMatrix *);
extern void gteScaleColumns(SelectionMatrix *, int *);
extern void TransMatrix(SelectionMatrix *, int *);

void setupSelectionView(int view) {
    int i = gSelectionViews[view].transform;
    gSelectionTransforms[i].coord.matrix = gGsIdentityMatrix;
    buildViewRotation(gSelectionTransforms[i].angle, &gSelectionTransforms[i].coord.matrix);
    gteScaleColumns(&gSelectionTransforms[i].coord.matrix, gSelectionTransforms[i].scale);
    TransMatrix(&gSelectionTransforms[i].coord.matrix, gSelectionTransforms[i].position);
    gSelectionTransforms[i].coord.flags = 0;
    gSelectionViews[view].coord = &gSelectionTransforms[i].coord;
}
