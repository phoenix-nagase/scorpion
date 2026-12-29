#include "selection_task.h"

typedef struct { short x, y, z, pad; int value; } MapLink;
typedef struct { short x, y; int data[8]; } MapSite;
typedef struct { u8 bytes[28]; } MapIcon;
extern MapLink gSelectionMapLinks[];
extern MapSite gSelectionMapSites[];
extern SelectionTask *createMenuSpriteGroup(short, void *, unsigned, MapIcon *);
extern u8 gSelectionMapLinkStatus[], gSelectionMapSiteStatus[];
extern u8 gSelectionMapLinkBody[], gSelectionMapSiteBody[], gSelectionMapBaseBody[], gSelectionMapMarkerBody[], gSelectionMapCursorBody[];
extern MapIcon gSelectionMapLinkAlt[], gSelectionMapLinkIcon[], gSelectionMapSiteAlt[], gSelectionMapBaseAlt[], gSelectionMapSiteIcon[], gSelectionMapBaseIcon[], gSelectionMapMarkerIcon[], gSelectionMapCursorIcons[];
short gSelectionMapLinkId, gSelectionMapSiteId, gSelectionMapBaseId, gSelectionMapMarkerId, gSelectionMapCursorId, gSelectionMapArrowId;
SelectionTask *gSelectionMapCursor;
extern SelectionTask *gSelectionMapArrows[];

#define INIT_LINK() \
    task->state[0] = gSelectionMapLinks[i].x; \
    task->state[1] = gSelectionMapLinks[i].y; \
    task->state[2] = gSelectionMapLinks[i].z; \
    task->state[3] = gSelectionMapLinks[i].value; \
    task->priority = 20; \
    task->mode = i

void createMapLinks(void) {
    int i;
    SelectionTask *task;
    for (i = 0; i < 23; i++) {
        switch (gSelectionMapLinkStatus[i]) {
        case 3: break;
        case 1: task = createMenuSpriteGroup(gSelectionMapLinkId, gSelectionMapLinkBody, 1, gSelectionMapLinkAlt);
            INIT_LINK();
            break;
        case 2: task = createMenuSpriteGroup(gSelectionMapLinkId, gSelectionMapLinkBody, 1, gSelectionMapLinkIcon);
            INIT_LINK();
            break;
        }
    }
}

#define INIT_SITE() \
    task->state[0] = gSelectionMapSites[i].x; \
    task->state[1] = gSelectionMapSites[i].y; \
    task->state[2] = gSelectionMapSiteStatus[i]; \
    task->state[3] = i; \
    task->priority = 20

void createMapSites(void) {
    int i;
    SelectionTask *task;
    for (i = 0; i < 18; i++) {
        switch (gSelectionMapSiteStatus[i]) {
        case 2: task = createMenuSpriteGroup(gSelectionMapSiteId, gSelectionMapSiteBody, 1, gSelectionMapSiteAlt);
            INIT_SITE();
            break;
        case 3: task = createMenuSpriteGroup(gSelectionMapBaseId, gSelectionMapBaseBody, 1, gSelectionMapBaseAlt);
            INIT_SITE();
            break;
        case 4: task = createMenuSpriteGroup(gSelectionMapSiteId, gSelectionMapSiteBody, 1, gSelectionMapSiteIcon);
            INIT_SITE();
            break;
        case 5: task = createMenuSpriteGroup(gSelectionMapBaseId, gSelectionMapBaseBody, 1, gSelectionMapBaseIcon);
            INIT_SITE();
            break;
        case 6:
        case 7: task = createMenuSpriteGroup(gSelectionMapMarkerId, gSelectionMapMarkerBody, 1, gSelectionMapMarkerIcon);
            INIT_SITE();
            break;
        }
    }
}

void createMapCursor(void) {
    int i;
    gSelectionMapCursor = createMenuSpriteGroup(gSelectionMapCursorId, gSelectionMapCursorBody, 1, gSelectionMapCursorIcons);
    gSelectionMapCursor->priority = 30;
    for (i = 0; i < 4; i++) {
        gSelectionMapArrows[i] = createMenuSpriteGroup(gSelectionMapArrowId, gSelectionMapCursorBody, 1, &gSelectionMapCursorIcons[i+1]);
        gSelectionMapArrows[i]->state[1] = i;
        gSelectionMapArrows[i]->priority = 30;
    }
}
