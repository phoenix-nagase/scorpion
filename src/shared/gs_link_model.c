#include "types.h"

typedef struct {
    s16 m[3][3];
    int t[3];
} GsAxisMatrix;

typedef struct {
    int flags;
    GsAxisMatrix local, world;
    int angles[3];
    s16 scale[3];
    int translation[3];
    void *parent, *child;
    void *model;
} GsModelNode;

typedef struct {
    int words[7];
} GsModelRecord;

extern GsAxisMatrix gGsIdentityMatrix;

void gsLinkModel(GsModelRecord *base, GsModelNode *node, int index) {
    node->model = base + index;
    node->scale[0] = node->scale[1] = node->scale[2] = 4096;
    node->translation[0] = node->translation[1] = node->translation[2] = 0;
    node->angles[0] = node->angles[1] = node->angles[2] = 0;
    node->parent = 0;
    node->child = 0;
    node->local = gGsIdentityMatrix;
    node->world = gGsIdentityMatrix;
}
