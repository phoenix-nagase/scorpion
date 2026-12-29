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

void gsApplyNodeAngles(GsAxisMatrix *matrix, StackEntry *entry) {
    gsApplyRotationY(matrix, entry->node->angle[1]);
    gsApplyRotationX(matrix, entry->node->angle[0]);
    gsApplyRotationZ(matrix, entry->node->angle[2]);
}

extern StackEntry gGsNodeStack[];

int gsUpdateNodeStack(Node **node) {
    int i = 0;

    while (*node && *node != (Node *)1) {
        if (gGsNodeStack[i].node != *node) {
            gGsNodeStack[i].node = *node;
            gGsNodeStack[i].valid = 0;
        }
        i++;
        *node = (*node)->parent;
    }
    return i - 1;
}

int gsFillNodeStack(Node *node) {
    int i = 0;

    while (node && node != (Node *)1) {
        gGsNodeStack[i].node = node;
        node = node->parent;
        i++;
    }
    return i - 1;
}

extern GsAxisMatrix gGsLightTransform;
void gsPushMatrix(void);
void gsPostMultiplyMatrix(GsAxisMatrix *, GsAxisMatrix *);
void gsPopMatrix(void);
void gsSetLightMatrix(GsAxisMatrix *);

void gsApplyLightTransform(GsAxisMatrix *matrix) {
    GsAxisMatrix light = gGsLightTransform;

    gsPushMatrix();
    gsPostMultiplyMatrix(&light, (GsAxisMatrix *)((u8 *)matrix + 36));
    gsPopMatrix();
    gsSetLightMatrix(&light);
}
