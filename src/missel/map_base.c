#include "selection_transform.h"
#include "../tittle/title_sprite.h"

int gMapPhase, gMapAction;
short gMapOffsetX, gMapOffsetY, gMapPanX, gMapSiteIndex;
short gMapCallbackAF0, gMapCallbackB00, gMapCallbackB34, gMapCallbackB88, gMapCallbackB3C;
SelectionTask *gMapPointerTarget, *gMapPointerTask, *gMapPopupTask, *gMapOptionsTask;
extern int gSelectionNewWingmen, gSelectionNewAircraft;
extern u8 gMapFlightBody[], gMapFlightSprite[], gMapPointerBody[], gMapPointerIcon[], gMapPopupBody[], gMapPopupFrame[], gMapPopupIcon[], gMapOptionsBody[], gMapOptions[];
extern void createMapCursor(void), createMapLinks(void), createMapSites(void), createMapPopup(short, short, int);
extern SelectionTask *createMenuSpriteGroup(short, void *, int, void *);
extern void playSelectionSound(int, int), destroyMenuGroup(SelectionTask *);
typedef struct { int head[2]; MissionPoint point; int fields[2]; TitleSprite *sprite; int tail[2]; } MapTile;
typedef struct { u8 values[4]; } TileUV;
typedef struct { short values[4]; } TileSize;
extern TileUV gMapTileV;
extern TileSize gMapTileHeights, gMapTileOffsets;

void updateMapTiles(SelectionTask *task) {
    TileUV uv = gMapTileV;
    TileSize heights = gMapTileHeights;
    TileSize offsets = gMapTileOffsets;
    SelectionSpriteGroup *g;
    register MapTile *node __asm__("$5"); /* FAKE(asm): keep tile in a1 */
    register u8 *body __asm__("$5");
    TitleSprite *sprite;
    int y;
    if (gMapPhase == 2) destroyMenuGroup(task);
    g = (SelectionSpriteGroup *)task->groups;
    switch (g->base.flags) {
    case 0:
        if (gMapPhase == 2) break;
        g->base.flags++;
        playSelectionSound(2, 0);
        g->scale.x = 64;
        g->scale.y = 64;
        g->growth.x = 381;
        gMapPhase = 4;
        break;
    case 1:
        if (g->scale.x + g->growth.x >= 8192) {
            g->scale.x = 8192;
            g->growth.x = 0;
            g->growth.y = 254;
        }
        if (g->scale.y + g->growth.y >= 8192) {
            g->scale.y = 8192;
            g->growth.y = 0;
            createMapLinks();
            createMapSites();
            createMapCursor();
            gMapPointerTarget = createMenuSpriteGroup(gMapCallbackAF0, gMapFlightBody, 1, gMapFlightSprite);
            gMapPointerTarget->priority = 40;
            gMapPointerTask = createMenuSpriteGroup(gMapCallbackB00, gMapPointerBody, 1, gMapPointerIcon);
            gMapPointerTask->priority = 45;
            gMapPopupTask = createMenuSpriteGroup(gMapCallbackB34, gMapPopupBody, 1, gMapPopupFrame);
            gMapPopupTask->priority = 40;
            if (gSelectionNewWingmen + gSelectionNewAircraft)
                createMapPopup(30, -186, ((gSelectionNewWingmen << 1) | gSelectionNewAircraft) - 1);
            body = gMapPopupBody;
            __asm__("" : : "r"(body)); /* FAKE(asm): load popup pointer first */
            createMenuSpriteGroup(gMapCallbackB88, body, 1, gMapPopupIcon);
        } else break;
        /* fall through */
    case 2:
    case 3:
        g->base.flags++;
        break;
    case 4:
        if (gMapPhase != 2) {
            gMapPhase = 0;
            g->base.flags++;
            gMapOptionsTask = createMenuSpriteGroup(gMapCallbackB3C, gMapOptionsBody, 3, gMapOptions);
            gMapOptionsTask->priority = 1;
        }
        break;
    case 5:
        if (g->position.x > gMapPanX) g->velocity.x = -2;
        if (g->position.x < gMapPanX) g->velocity.x = 2;
        if (g->position.y > gMapSiteIndex) g->velocity.y = -2;
        if (g->position.y < gMapSiteIndex) g->velocity.y = 2;
        if (__builtin_abs(g->position.x - gMapPanX) < 2) g->velocity.x = 0;
        if (__builtin_abs(g->position.y - gMapSiteIndex) < 2) g->velocity.y = 0;
        node = (MapTile *)g->base.nodes;
        sprite = node->sprite;
        sprite->r = 28;
        sprite->g = 28;
        sprite->b = 28;
        if (gMapPhase == 1) {
            register u8 next __asm__("$3"); /* FAKE(asm): preserve the phase register */
            short speed;
            playSelectionSound(3, 0);
            if (gMapAction) {
                next = g->base.flags;
                g->velocity.x = 0;
                g->velocity.y = 0;
                speed = -255;
                g->growth.x = speed;
            } else {
                speed = -384;
                next = g->base.flags;
                g->velocity.x = 0;
                g->velocity.y = 0;

            }
            g->growth.y = speed;
            g->fields[0] = 0;
            __asm__(""); /* FAKE(asm): clear motion before advancing */
            g->base.flags = next + 1;
        }
        break;
    case 6:
        if (g->scale.x + g->growth.x < 0) gMapPhase = 2;
        if (g->fields[0]) {
            g->growth.x = -64;
            g->growth.y = -64;
            g->spin = 32768;
        }
        if (gMapAction) {
            if (g->scale.x + g->growth.x <= 2048) g->fields[0] |= 1;
        } else {
            if (g->scale.y + g->growth.y <= 64) {
                g->scale.y = 64;
                g->growth.y = 0;
                g->growth.x = -384;
            }
            if (g->scale.x + g->growth.x <= 64) g->fields[0] |= 1;
        }
    }
    gMapOffsetX = g->position.x + g->velocity.x;
    gMapOffsetY = g->position.y + g->velocity.y;
    if (gMapPhase != 1) {
        register MapTile *node __asm__("$5") = (MapTile *)g->base.nodes; /* FAKE(asm): preserve clipping registers */
        register TitleSprite *sprite __asm__("$6");
        register int amount __asm__("$7");
        register u8 trim __asm__("$4");
        register int copy __asm__("$3");
        register u16 temp __asm__("$2");
        y = (g->position.y - 144) / 2;
        amount = __builtin_abs(y);
        copy = amount;
        if (y < 0) {
            trim = copy;
            sprite = node->sprite;
            sprite->h = heights.values[0] - (u8)trim;
            temp = uv.values[0];
            sprite->v = temp + trim;
            node->point.y = amount + offsets.values[0];
            node++;
            sprite = node->sprite;
            sprite->h = heights.values[1] - amount;
            temp = uv.values[1];
            sprite->v = temp + trim;
            temp = offsets.values[1];
            node->point.y = amount + temp;
            __asm__("" : : "r"(amount), "r"(trim)); /* FAKE(asm): keep clipping amounts live */
        }
        node = (MapTile *)g->base.nodes;
        y = (g->position.y + 128) / 2;
        copy = __builtin_abs(y);
        if (y > 0) {
            node += 2;
            copy = (u8)copy;
            sprite = node[0].sprite;
            sprite->h = heights.values[2] - copy;
            sprite = node[1].sprite;
            sprite->h = heights.values[3] - copy;
        }
    }
}
