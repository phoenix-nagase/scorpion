#include "selection_transform.h"
#include "../tittle/title_sprite.h"

extern TaskMatrix gGsIdentityMatrix, gGsViewMatrix;
extern SelectionVector gMenuZeroVector;
extern int RotTransPers(SelectionAngles *, MissionPoint *, int *, int *);

void transformSelectionModel(SelectionModelNode *node) {
    SelectionVector pos, scale;
    SelectionAngles angles;
    SelectionModelGroup *group;
    TaskCoord *coord;
    if (node->active) {
        pos = node->position;
        subtractMissionVector(&pos, &node->origin);
        angles = node->rotation;
        scale = node->scale;
        group = node->parent;
        if (group && group->type == 0x1000001) {
            addMissionVector(&pos, &group->relative);
            addMissionShortVector(&angles, &group->rotation);
            addMissionVector(&scale, &group->scale);
        }
        coord = node->coord;
        coord->matrix = gGsIdentityMatrix;
        coord->matrix.t[0] = pos.x;
        coord->matrix.t[1] = pos.y;
        coord->matrix.t[2] = pos.z;
        gteScaleColumns(&coord->matrix, &scale);
        buildViewRotation(&angles, &coord->matrix);
        node->coord->dirty = 0;
    }
}

typedef struct {
    int state[3];
    TitleSprite *sprite;
    int field;
    SelectionVector origin;
    SelectionVector *position;
    int other;
} SelectionBillboard;

void projectSelectionBillboard(SelectionBillboard *node) {
    SelectionVector pos = gMenuZeroVector;
    SelectionAngles vector;
    MissionPoint point;
    int depth, flags;
    if (node->position) {
        pos = *node->position;
    }
    subtractMissionVector(&pos, &node->origin);
    narrowMissionVector(&pos, &vector);
    SetTransMatrix(&gGsViewMatrix);
    gsLoadRotation(&gGsViewMatrix);
    RotTransPers(&vector, &point, &depth, &flags);
    node->sprite->x = point.x;
    node->sprite->y = point.y;
}

typedef struct {
    int type, state;
    MissionPoint position, screen;
    int other;
    TitleSprite *sprite;
    int flags;
    SelectionSpriteGroup *parent;
} TaskSpriteNode;

void transformSelectionSprite(TaskSpriteNode *node) {
    SelectionSpriteGroup *g = node->parent;
    if (g->base.type == 0x1000002) {
        node->sprite->x = node->screen.x;
        node->sprite->y = node->screen.y;
        node->sprite->rotation = g->rotation;
        node->sprite->scaleX = g->scale.x;
        node->sprite->scaleY = g->scale.y;
    }
}

void transformSelectionLine(SelectionRectNode *node) {
    MissionPoint point;
    SelectionLineGroup *group = node->parent;
    if (group->type == 0x1000003) {
        point = group->first;
        addMissionPoint(&point, &node->offset);
        node->shape->x = point.x;
        node->shape->y = point.y;
        point = group->second;
        addMissionPoint(&point, &node->offset);
        node->shape->w = point.x;
        node->shape->h = point.y;
    }
}

void transformSelectionRect(SelectionRectNode *node) {
    MissionPoint a, b;
    SelectionLineGroup *group = node->parent;
    if (group->type == 0x1000003) {
        a = group->first;
        addMissionPoint(&a, &node->offset);
        node->shape->x = a.x;
        node->shape->y = a.y;
        b = group->second;
        addMissionPoint(&b, &node->offset);
        if (a.x < b.x) {
            node->shape->x = a.x;
            node->shape->w = b.x - a.x;
        } else {
            node->shape->x = b.x;
            node->shape->w = a.x - b.x;
        }
        if (a.y < b.y) {
            node->shape->y = a.y;
            node->shape->h = b.y - a.y;
        } else {
            node->shape->y = b.y;
            node->shape->h = a.y - b.y;
        }
    }
}

void advanceSelectionModelGroup(SelectionModelGroup *g) {
    u8 pad[40]; /* FAKE(pad): retain model workspace */
    addMissionVector(&g->position, &g->velocity);
    g->relative = g->position;
    subtractMissionVector(&g->relative, &g->origin);
    addMissionShortVector(&g->rotation, &g->spin);
    addMissionVector(&g->scale, &g->growth);
}

extern SelectionVector gSelectionProjected, gSelectionScale, gSelectionTranslation;
extern SelectionAngles gSelectionProjectionAngles;
extern SelectionAngles gSelectionProjectionInput;
extern void TransMatrix(TaskMatrix *, SelectionVector *);
extern void RotTrans(SelectionAngles *, SelectionVector *, int *);

void advanceSelectionSpriteGroup(SelectionSpriteGroup *g) {
    TaskMatrix matrix;
    int flags;
    int x, y;
    unsigned i, n;
    TaskSpriteNode *nodes;
    addMissionPoint(&g->position, &g->velocity);
    addMissionPoint(&g->scale, &g->growth);
    x = -g->pivot.x;
    y = -g->pivot.y;
    g->rotation += g->spin;
    gSelectionProjectionAngles.z = g->rotation / 360;
    buildViewRotation(&gSelectionProjectionAngles, &matrix);
    gSelectionScale.x = g->scale.x;
    gSelectionScale.y = g->scale.y;
    gteScaleColumns(&matrix, &gSelectionScale);
    gSelectionTranslation.x = g->position.x + g->origin.x - x;
    gSelectionTranslation.y = g->position.y + g->origin.y - y;
    TransMatrix(&matrix, &gSelectionTranslation);
    SetTransMatrix(&matrix);
    gsLoadRotation(&matrix);
    n = g->base.count;
    if (g->base.nodes->type == 0x2000002) {
        nodes = (TaskSpriteNode *)g->base.nodes;
        for (i = 0; i < n; i++, nodes++) {
            gSelectionProjectionInput.x = nodes->position.x + x;
            gSelectionProjectionInput.y = nodes->position.y + y;
            RotTrans(&gSelectionProjectionInput, &gSelectionProjected, &flags);
            nodes->screen.x = gSelectionProjected.x;
            nodes->screen.y = gSelectionProjected.y;
        }
    }
}

void advanceSelectionLineGroup(SelectionLineGroup *g) {
    addMissionPoint(&g->start, &g->v1);
    addMissionPoint(&g->end, &g->v2);
    g->first = g->start;
    g->second = g->end;
    subtractMissionPoint(&g->first, &g->origin);
    subtractMissionPoint(&g->second, &g->origin);
}
