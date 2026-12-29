#include "types.h"

extern int bootPrintf(const char *, ...);

typedef struct {
    int type;
    u8 pad04[6];
    u16 index;
    void *object;
    u16 field10, spriteIndex;
    void *sprite;
} MenuHandle;

extern const char gMenuLineFull[];
extern u8 gMenuLineUsed[];

int findMenuLine(void) {
    int i;
    for (i = 0; i < 15; i++) {
        if (!gMenuLineUsed[i]) {
            return i;
        }
    }
    bootPrintf(gMenuLineFull);
    return -1;
}

extern u8 gMenuLinePool[][16];

int reserveMenuLine(MenuHandle *node) {
    int index = findMenuLine();
    void *item;
    if (index == -1) {
        return -1;
    }
    gMenuLineUsed[index] = 1;
    item = gMenuLinePool[index];
    if (node->type == 0x2000003) {
        node->index = index;
        node->object = item;
    }
    return 1;
}

void releaseMenuLine(MenuHandle *node, int index) {
    if (node->type == 0x2000003) {
        index = node->index;
    }
    gMenuLineUsed[index] = 0;
}

extern const char gMenuBoxFull[];
extern u8 gMenuBoxUsed[];

int findMenuBox(void) {
    int i;
    for (i = 0; i < 7; i++) {
        if (!gMenuBoxUsed[i]) {
            return i;
        }
    }
    bootPrintf(gMenuBoxFull);
    return -1;
}

extern u8 gMenuBoxPool[][16];

int reserveMenuBox(MenuHandle *node) {
    int index = findMenuBox();
    void *item;
    if (index == -1) {
        return -1;
    }
    gMenuBoxUsed[index] = 1;
    item = gMenuBoxPool[index];
    if (node->type == 0x2000004) {
        node->index = index;
        node->object = item;
    }
    return 1;
}

void releaseMenuBox(MenuHandle *node, int index) {
    if (node->type == 0x2000004) {
        index = node->index;
    }
    gMenuBoxUsed[index] = 0;
}

extern const char gMenuSpriteFull[];
extern u8 gMenuSpriteUsed[];

int findMenuSprite(void) {
    int i;
    for (i = 0; i < 127; i++) {
        if (!gMenuSpriteUsed[i]) {
            return i;
        }
    }
    bootPrintf(gMenuSpriteFull);
    return -1;
}

extern u8 gMenuSpritePool[][36];

int reserveMenuSprite(MenuHandle *node) {
    int index = findMenuSprite();
    void *item;
    if (index == -1) {
        return -1;
    }
    gMenuSpriteUsed[index] = 1;
    item = gMenuSpritePool[index];
    switch (node->type) {
    case 0x2000001:
        node->index = index;
        node->object = item;
        break;
    case 0x2000002:
        node->spriteIndex = index;
        node->sprite = item;
        break;
    }
    return 1;
}

void releaseMenuSprite(MenuHandle *node, int index) {
    switch (node->type) {
    case 0x2000001:
        index = node->index;
        break;
    case 0x2000002:
        index = node->spriteIndex;
        break;
    }
    gMenuSpriteUsed[index] = 0;
}

typedef struct {
    int type;
    u8 id, order, active, field07;
    u16 index;
    u8 pad0A[46];
} MenuContainer;

extern const char gMenuContainerFull[];
extern MenuContainer *gMenuContainerUsed[];

int findMenuContainer(void) {
    int i;
    for (i = 0; i < 127; i++) {
        if (!gMenuContainerUsed[i]) {
            return i;
        }
    }
    bootPrintf(gMenuContainerFull);
    return -1;
}

extern u8 gMenuContainerFlags[];
extern MenuContainer gMenuContainers[];

void bindMenuContainer(int i, MenuContainer *node) {
    gMenuContainerUsed[i] = node;
    node->index = i;
}

void freeMenuContainer(MenuContainer *node) {
    int i = node->index;
    gMenuContainerUsed[i] = 0;
    node->active = 0;
    gMenuContainerFlags[i] = 0;
}

MenuContainer *allocMenuContainer(void) {
    MenuContainer *node;
    int index = findMenuContainer();
    __asm__ volatile("" : "=r"(node)); /* FAKE(asm): retail tests incoming s0 instead of the search result */

    if (node == (MenuContainer *)-1) {
        return (MenuContainer *)-1;
    }
    node = &gMenuContainers[index];
    bindMenuContainer(index, node);
    return node;
}
extern u8 gMenuShapeUsed[];

int findMenuShape(void) {
    int i;
    for (i = 0; i < 63; i++) {
        if (!gMenuShapeUsed[i]) {
            return i;
        }
    }
    bootPrintf(gMenuLineFull);
    return -1;
}

typedef struct { int type, flags; short index; u8 pad0A[42]; } MenuShape;
extern MenuShape gMenuShapePool[];

void bindMenuShape(int i, MenuShape *node) {
    gMenuShapeUsed[i] = 1;
    node->index = i;
}

void freeMenuShape(MenuShape *node) {
    gMenuShapeUsed[node->index] = 0;
}

MenuShape *allocMenuShape(void) {
    MenuShape *node;
    int index = findMenuShape();
    if (index == -1) {
        return (MenuShape *)-1;
    }
    node = &gMenuShapePool[index];
    bindMenuShape(index, node);
    return node;
}

extern const char gMenuBody2DFull[];
extern u8 gMenuBody2DUsed[];

int findMenuBody2D(void) {
    int i;
    for (i = 0; i < 127; i++) {
        if (!gMenuBody2DUsed[i]) {
            return i;
        }
    }
    bootPrintf(gMenuBody2DFull);
    return -1;
}

typedef struct { int type, flags; short index; u8 pad0A[46]; } MenuBody2D;
extern MenuBody2D gMenuBody2DPool[];

void bindMenuBody2D(int i, MenuBody2D *node) {
    gMenuBody2DUsed[i] = 1;
    node->index = i;
}

void freeMenuBody2D(MenuBody2D *node) {
    gMenuBody2DUsed[node->index] = 0;
}

MenuBody2D *allocMenuBody2D(void) {
    MenuBody2D *node;
    int index = findMenuBody2D();
    if (index == -1) {
        return (MenuBody2D *)-1;
    }
    node = &gMenuBody2DPool[index];
    bindMenuBody2D(index, node);
    return node;
}

extern const char gMenuBody3DFull[];
extern u8 gMenuBody3DUsed[];

int findMenuBody3D(void) {
    int i;
    for (i = 0; i < 63; i++) {
        if (!gMenuBody3DUsed[i]) {
            return i;
        }
    }
    bootPrintf(gMenuBody3DFull);
    return -1;
}

typedef struct { int type, flags; short index; u8 pad0A[206]; } MenuBody3D;
extern MenuBody3D gMenuBody3DPool[];

void bindMenuBody3D(int i, MenuBody3D *node) {
    gMenuBody3DUsed[i] = 1;
    node->index = i;
}

void freeMenuBody3D(MenuBody3D *node) {
    gMenuBody3DUsed[node->index] = 0;
}

MenuBody3D *allocMenuBody3D(void) {
    MenuBody3D *node;
    int index = findMenuBody3D();
    if (index == -1) {
        return (MenuBody3D *)-1;
    }
    node = &gMenuBody3DPool[index];
    bindMenuBody3D(index, node);
    return node;
}

typedef struct { int fields[2]; u16 index; u8 pad[18]; } MenuLineNode;
extern MenuLineNode gMenuLineNodes[];
extern u8 gMenuLineNodeUsed[];
extern const char gMenuLineNodesFull[];

int findMenuLineNodes(int count) {
    int i, j;
    u8 used;
    for (i = 0; i < 15; i++) {
        used = 0;
        for (j = 0; j < count; j++) {
            used += gMenuLineNodeUsed[i + j];
        }
        if (!used) {
            return i;
        }
    }
    bootPrintf(gMenuLineNodesFull);
    return -1;
}

void bindMenuLineNode(int i, MenuLineNode *node) {
    gMenuLineNodeUsed[i] = 1;
    node->index = i;
}

void freeMenuLineNode(MenuLineNode *node) {
    gMenuLineNodeUsed[node->index] = 0;
}

MenuLineNode *allocMenuLineNodes(unsigned count) {
    unsigned i;
    MenuLineNode *node, *next;
    int index = findMenuLineNodes(count);
    if (index == -1) {
        return (MenuLineNode *)-1;
    }
    node = &gMenuLineNodes[index];
    next = node;
    for (i = 0; i < count; i++) {
        bindMenuLineNode(index + i, next);
        next++;
    }
    return node;
}

typedef struct { int fields[2]; u16 index; u8 pad[18]; } MenuBoxNode;
extern MenuBoxNode gMenuBoxNodes[];
extern u8 gMenuBoxNodeUsed[];
extern const char gMenuBoxNodesFull[];

int findMenuBoxNodes(int count) {
    int i, j;
    u8 used;
    for (i = 0; i < 7; i++) {
        used = 0;
        for (j = 0; j < count; j++) {
            used += gMenuBoxNodeUsed[i + j];
        }
        if (!used) {
            return i;
        }
    }
    bootPrintf(gMenuBoxNodesFull);
    return -1;
}

void bindMenuBoxNode(int i, MenuBoxNode *node) {
    gMenuBoxNodeUsed[i] = 1;
    node->index = i;
}

void freeMenuBoxNode(MenuBoxNode *node) {
    gMenuBoxNodeUsed[node->index] = 0;
}

MenuBoxNode *allocMenuBoxNodes(unsigned count) {
    unsigned i;
    MenuBoxNode *node, *next;
    int index = findMenuBoxNodes(count);
    if (index == -1) {
        return (MenuBoxNode *)-1;
    }
    node = &gMenuBoxNodes[index];
    next = node;
    for (i = 0; i < count; i++) {
        bindMenuBoxNode(index + i, next);
        next++;
    }
    return node;
}

typedef struct { int fields[4]; u16 index; u8 pad[14]; } MenuSpriteNode;
extern MenuSpriteNode gMenuSpriteNodes[];
extern u8 gMenuSpriteNodeUsed[];
extern const char gMenuSpriteNodesFull[];

int findMenuSpriteNodes(int count) {
    int i, j;
    int used;
    for (i = 0; i < 127; i++) {
        used = 0;
        for (j = i; j < i + count; j++) {
            int loaded = gMenuSpriteNodeUsed[j];
            loaded += used;
            used = loaded;
        }
        if (!used) {
            return i;
        }
    }
    bootPrintf(gMenuSpriteNodesFull);
    return -1;
}

void bindMenuSpriteNode(int i, MenuSpriteNode *node) {
    gMenuSpriteNodeUsed[i] = 1;
    node->index = i;
}

void freeMenuSpriteNode(MenuSpriteNode *node) {
    gMenuSpriteNodeUsed[node->index] = 0;
}

MenuSpriteNode *allocMenuSpriteNodes(unsigned count) {
    unsigned i;
    MenuSpriteNode *node, *next;
    int index = findMenuSpriteNodes(count);
    if (index == -1) {
        return (MenuSpriteNode *)-1;
    }
    node = &gMenuSpriteNodes[index];
    next = node;
    for (i = 0; i < count; i++) {
        bindMenuSpriteNode(index + i, next);
        next++;
    }
    return node;
}

typedef struct { int fields[2]; u16 index; u8 pad[34]; } MenuViewNode;
extern MenuViewNode gMenuViewNodes[];
extern u8 gMenuViewNodeUsed[];
extern const char gMenuViewNodesFull[];

int findMenuViewNodes(int count) {
    int i, j;
    int used;
    for (i = 0; i < 15; i++) {
        used = 0;
        for (j = i; j < i + count; j++) {
            int loaded = gMenuViewNodeUsed[j];
            loaded += used;
            used = loaded;
        }
        if (!used) {
            return i;
        }
    }
    bootPrintf(gMenuViewNodesFull);
    return -1;
}

void bindMenuViewNode(int i, MenuViewNode *node) {
    gMenuViewNodeUsed[i] = 1;
    node->index = i;
}

void freeMenuViewNode(MenuViewNode *node) {
    gMenuViewNodeUsed[node->index] = 0;
}

MenuViewNode *allocMenuViewNodes(unsigned count) {
    unsigned i;
    MenuViewNode *node, *next;
    int index = findMenuViewNodes(count);
    if (index == -1) {
        return (MenuViewNode *)-1;
    }
    node = &gMenuViewNodes[index];
    next = node;
    for (i = 0; i < count; i++) {
        bindMenuViewNode(index + i, next);
        next++;
    }
    return node;
}
