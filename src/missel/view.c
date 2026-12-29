#include "selection_view.h"

extern SelectionTransform gSelectionTransforms[];
extern SelectionMatrix gGsIdentityMatrix;
extern void func_80054EB0(short *, SelectionMatrix *);
extern void func_800540A0(SelectionMatrix *, int *);
extern void func_8005407C(SelectionMatrix *, int *);

void setupSelectionView(int view) {
    int i = gSelectionViews[view].transform;
    gSelectionTransforms[i].coord.matrix = gGsIdentityMatrix;
    func_80054EB0(gSelectionTransforms[i].angle, &gSelectionTransforms[i].coord.matrix);
    func_800540A0(&gSelectionTransforms[i].coord.matrix, gSelectionTransforms[i].scale);
    func_8005407C(&gSelectionTransforms[i].coord.matrix, gSelectionTransforms[i].position);
    gSelectionTransforms[i].coord.flags = 0;
    gSelectionViews[view].coord = &gSelectionTransforms[i].coord;
}
