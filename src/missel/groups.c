#include "types.h"

typedef struct {
    unsigned type;
    short id;
    u8 pad06[42];
    unsigned count;
    void *body;
} MenuGroupHandle;
typedef struct {
    unsigned type;
    u8 pad04[6];
    short count;
    void *nodes;
} MenuBodyHeader;
typedef struct { int fields[6]; MenuBodyHeader *owner; } MenuShapePart;
typedef struct { int fields[7]; MenuBodyHeader *owner; } MenuSpritePart;

extern MenuGroupHandle *allocMenuContainer(void);
extern MenuGroupHandle *initSelectionTask(MenuGroupHandle *);
extern MenuBodyHeader *allocMenuShape(void);
extern MenuBodyHeader *allocMenuBody2D(void);
extern void initMenuLineBody(MenuBodyHeader *, void *);
extern void initMenuSpriteBody(MenuBodyHeader *, void *);

extern MenuShapePart *allocMenuLineNodes(unsigned);
extern void initMenuLine(MenuShapePart *, void *);
extern int reserveMenuLine(MenuShapePart *);
extern void setMenuLine(MenuShapePart *, void *);

extern MenuShapePart *allocMenuBoxNodes(unsigned);
extern void initMenuBox(MenuShapePart *, void *);
extern int reserveMenuBox(MenuShapePart *);
extern void setMenuBox(MenuShapePart *, void *);

extern MenuSpritePart *allocMenuSpriteNodes(unsigned);
extern void initMenuSprite(MenuSpritePart *, void *);
extern int reserveMenuSprite(MenuSpritePart *);
extern void setMenuSprite(MenuSpritePart *, void *);


extern void releaseSelectionNode(unsigned, void *);
extern void freeMenuBody3D(void *);
extern void freeMenuBody2D(void *);
extern void freeMenuShape(void *);
extern void freeMenuContainer(MenuGroupHandle *);

void destroyMenuBody(unsigned index, MenuBodyHeader *base) {
    unsigned i, count;
    void *nodes;
    MenuBodyHeader *body;
    switch (base->type) {
    case 0x1000000:
        break;
    case 0x1000001:
        body = (MenuBodyHeader *)((u8 *)base + index * 216);
        count = body->count;
        nodes = body->nodes;
        for (i = 0; i < count; i++) {
            releaseSelectionNode(i, nodes);
        }
        freeMenuBody3D(body);
        break;
    case 0x1000002:
        body = (MenuBodyHeader *)((u8 *)base + index * 56);
        count = body->count;
        nodes = body->nodes;
        for (i = 0; i < count; i++) {
            releaseSelectionNode(i, nodes);
        }
        freeMenuBody2D(body);
        break;
    case 0x1000003:
        body = (MenuBodyHeader *)((u8 *)base + index * 52);
        count = body->count;
        nodes = body->nodes;
        for (i = 0; i < count; i++) {
            releaseSelectionNode(i, nodes);
        }
        freeMenuShape(body);
        break;
    }
}

void destroyMenuGroup(MenuGroupHandle *group) {
    unsigned i;
    for (i = 0; i < group->count; i++) {
        destroyMenuBody(i, group->body);
    }
    freeMenuContainer(group);
}

MenuGroupHandle *createMenuLineGroup(short id, void *def, unsigned count, u8 (*parts)[16]) {
    MenuGroupHandle *group;
    MenuBodyHeader *body;
    MenuShapePart *node;
    unsigned i;

    group = allocMenuContainer();
    if (group == (MenuGroupHandle *)-1) {
        return (MenuGroupHandle *)-1;
    }
    initSelectionTask(group);
    body = allocMenuShape();
    if (body == (MenuBodyHeader *)-1) {
        return (MenuGroupHandle *)-1;
    }
    initMenuLineBody(body, def);
    group->body = body;
    group->count = 1;
    node = allocMenuLineNodes(count);
    body->count = count;
    body->nodes = node;
    for (i = 0; i < count; i++, node++, parts++) {
        initMenuLine(node, parts);
        if (reserveMenuLine(node) == -1) {
            return (MenuGroupHandle *)-1;
        }
        setMenuLine(node, parts);
        node->owner = body;
    }
    group->id = id;
    return group;
}

MenuGroupHandle *createMenuBoxGroup(short id, void *def, unsigned count, u8 (*parts)[16]) {
    MenuGroupHandle *group;
    MenuBodyHeader *body;
    MenuShapePart *node;
    unsigned i;

    group = allocMenuContainer();
    if (group == (MenuGroupHandle *)-1) {
        return (MenuGroupHandle *)-1;
    }
    initSelectionTask(group);
    body = allocMenuShape();
    if (body == (MenuBodyHeader *)-1) {
        return (MenuGroupHandle *)-1;
    }
    initMenuLineBody(body, def);
    group->body = body;
    group->count = 1;
    node = allocMenuBoxNodes(count);
    body->count = count;
    body->nodes = node;
    for (i = 0; i < count; i++, node++, parts++) {
        initMenuBox(node, parts);
        if (reserveMenuBox(node) == -1) {
            return (MenuGroupHandle *)-1;
        }
        setMenuBox(node, parts);
        node->owner = body;
    }
    group->id = id;
    return group;
}

MenuGroupHandle *createMenuSpriteGroup(short id, void *def, unsigned count, u8 (*parts)[28]) {
    MenuGroupHandle *group;
    MenuBodyHeader *body;
    MenuSpritePart *node;
    unsigned i;

    group = allocMenuContainer();
    if (group == (MenuGroupHandle *)-1) {
        return (MenuGroupHandle *)-1;
    }
    initSelectionTask(group);
    body = allocMenuBody2D();
    if (body == (MenuBodyHeader *)-1) {
        return (MenuGroupHandle *)-1;
    }
    initMenuSpriteBody(body, def);
    group->body = body;
    group->count = 1;
    node = allocMenuSpriteNodes(count);
    body->count = count;
    body->nodes = node;
    for (i = 0; i < count; i++, node++, parts++) {
        initMenuSprite(node, parts);
        if (reserveMenuSprite(node) == -1) {
            return (MenuGroupHandle *)-1;
        }
        setMenuSprite(node, parts);
        node->owner = body;
    }
    group->id = id;
    return group;
}

typedef struct MenuCoordinate {
    int field00;
    void *parent;
    u8 pad08[64];
    struct MenuCoordinate *link;
} MenuCoordinate;

typedef struct {
    int type, flags;
    MenuBodyHeader *body;
    u8 pad0C[56];
    MenuCoordinate *object;
    MenuCoordinate *coord;
} MenuModelPart;

extern void gsInitCoordinate(int, MenuCoordinate *);

void bindMenuModel(MenuModelPart *part, MenuCoordinate *obj, MenuCoordinate *coord) {
    part->object = obj;
    obj->parent = coord;
    gsInitCoordinate(0, coord);
    part->coord = coord;
}

void linkMenuModels(MenuBodyHeader *body, unsigned count, MenuModelPart *nodes, u8 *parents) {
    MenuCoordinate *coords[20];
    MenuModelPart *part;
    unsigned i;
    body->count = count;
    body->nodes = nodes;
    part = nodes;
    for (i = 0; i < count; i++, part++) {
        coords[i] = part->coord;
    }
    part = nodes;
    for (i = 0; i < count; i++, part++) {
        if (parents[i] == 255) {
            part->coord->link = 0;
            part->body = body;
        } else {
            part->coord->link = coords[parents[i]];
            part->body = 0;
        }
    }
}

void attachMenuGroup(short id, unsigned count, void *body) {
    MenuGroupHandle *group = allocMenuContainer();
    if (group == (MenuGroupHandle *)-1) {
        return;
    }
    initSelectionTask(group);
    group->id = id;
    group->body = body;
    group->count = count;
}
