#include "selection_transform.h"

typedef struct {
    u8 layer, fields[3];
    MissionPoint position, origin, pivot;
} SelectionBodyDef;

extern MissionPoint gSelectionZeroPoint;

void initMenuSpriteBody(SelectionSpriteGroup *body, SelectionBodyDef *def) {
    MissionPoint zero = gSelectionZeroPoint;
    body->base.type = 0x1000002;
    body->base.layer = def->layer;
    body->base.flags = 0;
    ((u8 *)body)[6] = 0;
    ((u8 *)body)[7] = 0;
    body->pivot.x = def->pivot.x;
    body->pivot.y = def->pivot.y;
    body->origin.x = def->origin.x;
    body->origin.y = def->origin.y;
    body->position.x = def->position.x;
    body->position.y = def->position.y;
    body->rotation = 0;
    body->scale.x = 4096;
    body->scale.y = 4096;
    body->velocity = zero;
    body->spin = 0;
    body->growth = zero;
    body->fields[0] = 0;
    body->fields[1] = 0;
}

void initMenuLineBody(SelectionLineGroup *body, SelectionBodyDef *def) {
    MissionPoint zero = gSelectionZeroPoint;
    body->type = 0x1000003;
    body->state[0] = def->layer;
    body->state[1] = 0;
    body->state[2] = 0;
    body->state[3] = 0;
    body->origin = zero;
    body->start.x = def->position.x;
    body->end.x = def->origin.x;
    body->start.y = def->position.y;
    body->end.y = def->origin.y;
    body->v1 = zero;
    body->v2 = zero;
    ((int *)body)[4] = 0;
    ((int *)body)[5] = 0;
}
