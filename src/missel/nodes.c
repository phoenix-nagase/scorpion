#include "types.h"

typedef struct { int x, y, z, pad; } MenuVector;
typedef struct { short x, y, z, pad; } MenuAngles;
typedef struct { int type; u8 id, order, active, field07; } MenuHeader;
typedef struct {
    MenuHeader header;
    int field08;
    MenuVector position, offset;
    MenuAngles rotation;
    MenuVector scale;
} SelectionTransformNode;
typedef struct {
    MenuHeader header;
    int field08, field0C, field10;
    MenuVector position;
    int field24;
    short field28, field2A;
} MenuView;
extern MenuVector gMenuZeroVector;
extern MenuAngles gMenuZeroAngles;

SelectionTransformNode *initMenuTransform(SelectionTransformNode *node) {
    MenuVector v = gMenuZeroVector;
    MenuAngles a = gMenuZeroAngles;
    node->header.type = 0x2000000;
    node->header.id = 0;
    node->header.order = 0;
    node->header.active = 1;
    node->position = v;
    node->offset = v;
    node->rotation = a;
    node->scale = v;
    return node;
}

MenuView *initMenuView(MenuView *node) {
    MenuVector v = gMenuZeroVector;
    MenuAngles a = gMenuZeroAngles; /* FAKE(dead): preserve the unused rotation copy */
    node->header.type = 0x2000001;
    node->header.id = 0;
    node->header.order = 0;
    node->header.active = 1;
    node->position = v;
    node->field10 = 0;
    node->field24 = 0;
    node->field2A = 0;
    node->field0C = 0;
    return node;
}

typedef struct {
    int attr;
    short x, y;
    u16 w, h, tpage;
    u8 u, v;
    u16 cx, cy;
    u8 r, g, b, pad;
    short mx, my, scaleX, scaleY;
    int rotate;
} SelectionSpriteNode;
typedef struct {
    MenuHeader header;
    short x, y;
    int field0C, field10;
    SelectionSpriteNode *sprite;
} SpriteNode;
typedef struct {
    u8 id, pad01, order, pad03;
    short x, y, mx, my;
    int attr;
    u16 w, h, tpage;
    u8 u, v;
    u16 cx, cy;
} SpriteDef;

void initMenuSprite(SpriteNode *node, SpriteDef *def) {
    node->header.type = 0x2000002;
    node->header.id = def->id;
    node->header.order = def->order;
    node->header.active = 1;
    node->x = def->x;
    node->y = def->y;
}

void setMenuSprite(SpriteNode *node, SpriteDef *def) {
    node->sprite->attr = def->attr;
    node->sprite->w = def->w;
    node->sprite->h = def->h;
    node->sprite->tpage = def->tpage;
    node->sprite->u = def->u;
    node->sprite->v = def->v;
    node->sprite->mx = def->mx;
    node->sprite->my = def->my;
    node->sprite->r = 128;
    node->sprite->g = 128;
    node->sprite->b = 128;
    node->sprite->cx = def->cx;
    node->sprite->cy = def->cy;
    node->sprite->scaleX = 4096;
    node->sprite->scaleY = 4096;
    node->sprite->rotate = 0;
    node->sprite->x = 640;
    node->sprite->y = 480;
}

typedef struct { int attr, field04, field08; u8 r, g, b; } MenuColor;
typedef struct {
    MenuHeader header;
    int field08;
    MenuColor *color;
    int field10;
    short x, y;
} ColorNode;
typedef struct {
    u8 id, pad01, order, pad03;
    short x, y;
    int attr;
    u8 r, g, b;
} ColorDef;

void initMenuLine(ColorNode *node, ColorDef *def) {
    node->header.type = 0x2000003;
    node->header.id = def->id;
    node->header.order = def->order;
    node->header.active = 1;
    node->x = def->x;
    node->y = def->y;
}

void setMenuLine(ColorNode *node, ColorDef *def) {
    node->color->attr = def->attr;
    node->color->r = def->r;
    node->color->g = def->g;
    node->color->b = def->b;
}

void initMenuBox(ColorNode *node, ColorDef *def) {
    node->header.type = 0x2000004;
    node->header.id = def->id;
    node->header.order = def->order;
    node->header.active = 1;
    node->x = def->x;
    node->y = def->y;
}

void setMenuBox(ColorNode *node, ColorDef *def) {
    node->color->attr = def->attr;
    node->color->r = def->r;
    node->color->g = def->g;
    node->color->b = def->b;
}

typedef struct { int type; short id, order; int fields[6]; } MenuGroup;

void initMenuGroup(MenuGroup *node) {
    node->type = 0x1000000;
    node->id = 0;
    node->order = 0;
    node->fields[0] = 0;
    node->fields[1] = 0;
    node->fields[2] = 0;
    node->fields[3] = 0;
    node->fields[4] = 0;
    node->fields[5] = 0;
}

typedef struct {
    MenuHeader header;
    short field08, field0A;
    int field0C;
    u8 pad10[0x58];
    MenuVector position, offset, field88;
    MenuAngles rotation;
    MenuVector scale, fieldB0;
    MenuAngles fieldC0;
    MenuVector fieldC8;
} MenuModel;

MenuModel *initMenuModel(MenuModel *node) {
    MenuVector v = gMenuZeroVector;
    MenuAngles a = gMenuZeroAngles;
    node->header.type = 0x1000001;
    node->header.id = 0;
    node->header.order = 0;
    node->header.active = 0;
    node->header.field07 = 0;
    node->position = v;
    node->offset = v;
    node->rotation = a;
    node->scale.x = 4096;
    node->scale.y = 4096;
    node->scale.z = 4096;
    node->fieldB0 = v;
    node->fieldC0 = a;
    node->fieldC8 = v;
    node->field0A = 0;
    node->field0C = 0;
    return node;
}
