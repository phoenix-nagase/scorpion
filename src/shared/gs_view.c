#include "types.h"

typedef struct {
    s16 m[3][3];
    int t[3];
} GsAxisMatrix;

typedef struct Node {
    int angle[3];
    s16 scale[3];
    int translation[3];
    struct Node *parent, *child;
} Node;

void gsApplyRotationY(GsAxisMatrix *, int);
void gsApplyRotationX(GsAxisMatrix *, int);
void gsApplyRotationZ(GsAxisMatrix *, int);

typedef struct {
    s16 valid, scaled;
    Node *node;
    GsAxisMatrix transform;
} StackEntry;

extern StackEntry gGsNodeStack[];

int gsScaleAxes(GsAxisMatrix *, s16, s16, s16);
void gsRotateVector(GsAxisMatrix *, int *, int *);
void gsPostMultiplyMatrix(GsAxisMatrix *, GsAxisMatrix *);

typedef struct {
    int eye[3], target[3], roll;
    Node *parent;
} GsView;

extern GsAxisMatrix gGsViewMatrix, gGsInitialView, gGsIdentityMatrix;
int gsLengthRoot(int);
void gsAxisRotation(GsAxisMatrix *, s16, s16, char);
int gsFillNodeStack(Node *);
void gsAppendInverseNode(GsAxisMatrix *, StackEntry *);

#define SQUARE(x) ((x) * (x))

int gsSetView(GsView *view) {
    GsAxisMatrix m;
    int t[4];
    int length, sine, cosine, i;
    int delta;

    gGsViewMatrix = gGsInitialView;
    gsApplyRotationZ(&gGsViewMatrix, -view->roll);
    length = gsLengthRoot(SQUARE(view->target[0] - view->eye[0]) +
                           SQUARE(view->target[1] - view->eye[1]) +
                           SQUARE(view->target[2] - view->eye[2]));
    if (!length)
        return 1;
    delta = view->eye[1] - view->target[1];
    sine = (delta << 12) / length;
    sine = -sine;
    delta = gsLengthRoot(SQUARE(view->target[0] - view->eye[0]) +
                          SQUARE(view->target[2] - view->eye[2]));
    cosine = (delta << 12) / length;
    gsAxisRotation(&m, sine, cosine, 'x');
    gsPostMultiplyMatrix(&gGsViewMatrix, &m);
    if (delta) {
        length = delta;
        delta = view->target[0] - view->eye[0];
        sine = (delta << 12) / length;
        delta = view->target[2] - view->eye[2];
        cosine = (delta << 12) / length;
        gsAxisRotation(&m, -sine, cosine, 'y');
        gsPostMultiplyMatrix(&gGsViewMatrix, &m);
    }
    t[0] = -view->eye[0];
    t[1] = -view->eye[1];
    t[2] = -view->eye[2];
    gsRotateVector(&gGsViewMatrix, t, gGsViewMatrix.t);
    length = gsFillNodeStack(view->parent);
    if (length == -1)
        return 0;
    m = gGsIdentityMatrix;
    for (i = 0; i <= length; i++)
        gsAppendInverseNode(&m, &gGsNodeStack[i]);
    gsRotateVector(&gGsViewMatrix, m.t, t);
    gGsViewMatrix.t[0] += t[0];
    gGsViewMatrix.t[1] += t[1];
    gGsViewMatrix.t[2] += t[2];
    gsPostMultiplyMatrix(&gGsViewMatrix, &m);
    return 0;
}

typedef struct {
    int flags;
    GsAxisMatrix transform, light;
    Node node;
} GsObjectState;

int gsUpdateNodeStack(Node **);
int gsAppendNode(GsAxisMatrix *, StackEntry *);
void gsApplyNodeAngles(GsAxisMatrix *, StackEntry *);

void gsUpdateTransform(GsObjectState *obj) {
    int scaled = 0;
    Node *node = &obj->node;
    int depth, i;

    depth = gsUpdateNodeStack(&node);
    obj->transform = gGsIdentityMatrix;
    for (i = depth; i >= 0; i--) {
        if (gGsNodeStack[i].valid == 128) {
            obj->transform = gGsNodeStack[i].transform;
            scaled = gGsNodeStack[i].scaled;
        } else {
            scaled |= gsAppendNode(&obj->transform, &gGsNodeStack[i]);
        }
    }
    if (scaled == 1) {
        obj->light = gGsIdentityMatrix;
        for (; depth >= 0; depth--)
            gsApplyNodeAngles(&obj->light, &gGsNodeStack[depth]);
    } else {
        obj->light = obj->transform;
    }
    if (node == (Node *)1)
        obj->flags |= 0x20000000;
    else
        obj->flags &= ~0x20000000;
}

int gsAppendNode(GsAxisMatrix *m, StackEntry *entry) {
    int t[4];
    int scaled;

    gsRotateVector(m, entry->node->translation, t);
    m->t[0] += t[0];
    m->t[1] += t[1];
    m->t[2] += t[2];
    gsApplyRotationY(m, entry->node->angle[1]);
    gsApplyRotationX(m, entry->node->angle[0]);
    gsApplyRotationZ(m, entry->node->angle[2]);
    scaled = gsScaleAxes(m, entry->node->scale[0], entry->node->scale[1], entry->node->scale[2]);
    if (!entry->valid) {
        entry->transform = *m;
        entry->valid = 128;
        entry->scaled = scaled;
    }
    return scaled;
}

void gsAppendInverseNode(GsAxisMatrix *m, StackEntry *entry) {
    int t[4];

    gsScaleAxes(m, 0x1000000 / entry->node->scale[0],
                   0x1000000 / entry->node->scale[1],
                   0x1000000 / entry->node->scale[2]);
    gsApplyRotationZ(m, -entry->node->angle[2]);
    gsApplyRotationX(m, -entry->node->angle[0]);
    gsApplyRotationY(m, -entry->node->angle[1]);
    gsRotateVector(m, entry->node->translation, t);
    m->t[0] -= t[0];
    m->t[1] -= t[1];
    m->t[2] -= t[2];
}
