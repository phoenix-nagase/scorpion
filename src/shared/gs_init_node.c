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

void gsInitNode(Node *parent, Node *node) {
    node->angle[0] = node->angle[1] = node->angle[2] = 0;
    node->scale[0] = node->scale[1] = node->scale[2] = 4096;
    node->translation[0] = node->translation[1] = node->translation[2] = 0;
    node->parent = parent;
    if (parent && parent != (Node *)1) {
        parent->child = node;
    }
}
