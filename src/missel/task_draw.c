#include "selection_transform.h"

typedef struct {
    void *object;
    unsigned key;
    short flags, type;
    int extra;
} SelectionItem;

volatile int gSelectionObjectCount;
extern SelectionItem *gSelectionItemList[];
extern void *gMissionWords[][5];
extern int gSelectionFrame;
void *gSelectionModelScratch;
extern void gsGetWorldAndScreenMatrices(void *, TaskMatrix *, TaskMatrix *);
extern void gsSetTransform(TaskMatrix *), gsTransformLight(TaskMatrix *);
extern void gsSortLinkedObject(void *, void *, int, void *);
extern void gsSortRotatedSprite(void *, void *, u16);
extern void GsSortLine(void *, void *, u16);
extern void gsSortBox(void *, void *, u16);

void sortMenuModel(SelectionItem *item) {
    TaskMatrix transform, light;
    void **model = item->object;
    gsGetWorldAndScreenMatrices(model[1], &light, &transform);
    gsTransformLight(&light);
    gsSetTransform(&transform);
    gsSortLinkedObject(model, gMissionWords[gSelectionFrame][item->flags], 2, gSelectionModelScratch);
}

#define SORT_ITEM(draw) \
    short z = item->extra; \
    void *obj = item->object; \
    if (z >= 0) { z >>= 2; draw(obj, gMissionWords[gSelectionFrame][item->flags], z); }

void sortMenuSprite(SelectionItem *item) {
    SORT_ITEM(gsSortRotatedSprite);
}

void sortMenuLine(SelectionItem *item) {
    SORT_ITEM(GsSortLine);
}

void sortMenuBox(SelectionItem *item) {
    SORT_ITEM(gsSortBox);
}

void drawSelectionItems(void) {
    unsigned i;
    for (i = 0; i < gSelectionObjectCount; i++) {
        SelectionItem *item = gSelectionItemList[i];
        switch (item->type) {
        case 0: sortMenuModel(item); break;
        case 1: sortMenuSprite(item); break;
        case 2: sortMenuLine(item); break;
        case 3: sortMenuBox(item); break;
        }
    }
}

/* PROTO: each release routine gets the slot from the node for this type. */
extern void releaseMenuSprite(void *), releaseMenuLine(void *), releaseMenuBox(void *);
extern void freeMenuViewNode(void *), freeMenuSpriteNode(void *), freeMenuLineNode(void *), freeMenuBoxNode(void *);

void releaseSelectionNode(unsigned i, SelectionNode *nodes) {
    switch (nodes->type) {
    case 0x2000000: break;
    case 0x2000001: {
        void *node = (u8 *)nodes + i * 44;
        releaseMenuSprite(node);
        freeMenuViewNode(node);
        break;
    }
    case 0x2000002: {
        void *node = (u8 *)nodes + i * 32;
        releaseMenuSprite(node);
        freeMenuSpriteNode(node);
        break;
    }
    case 0x2000003: {
        void *node = (u8 *)nodes + i * 28;
        releaseMenuLine(node);
        freeMenuLineNode(node);
        break;
    }
    case 0x2000004: {
        void *node = (u8 *)nodes + i * 28;
        releaseMenuBox(node);
        freeMenuBoxNode(node);
        break;
    }
    }
}
