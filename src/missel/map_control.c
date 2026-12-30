#include "campaign.h"
#include "selection_transform.h"

extern CampaignState *gSelectionState;
extern unsigned gSelectionFrames;
extern volatile u16 gScorePortPressed[];
extern u8 gSelectionMapSiteStatus[];
typedef struct { u8 count, site[8], link[8], data[19]; } MapEdges;
extern MapEdges gMapEdges[];
typedef struct { MissionPoint position; short field, index; u8 fields[28]; } MapControlSite;
extern MapControlSite gSelectionMapSites[];
volatile int *gMapSource, *gMapTarget;
int gMapPhase, gMapAction, gMapSelection, gMapSourceChanged, gMapTargetChanged, gMapRouteDirty, gMapRouteIndex;
short gMapOffsetX, gMapOffsetY, gMapSiteIndex;
SelectionTask *gMapPointerTarget;
extern void playSelectionSound(int, int), destroyMenuGroup(SelectionTask *), updateMapRoutes(void);

#define NEXT_SITE() \
    site = gMapEdges[*gMapSource].site[i]; \
    status = gSelectionMapSiteStatus[site]; \
    if ((status >= 3 && status != 5) || (gSelectionState->progress[4] & 0x20000)) { \
        gMapRouteIndex = i; \
        break; \
    }

void updateMapRoute(SelectionTask *task) {
    SelectionSpriteGroup *g = (SelectionSpriteGroup *)task->groups;
    int site, status, i, count;
    gMapSourceChanged = 0;
    gMapTargetChanged = 0;
    gMapSelection = 0;
    if (gMapPhase == 5 && (gScorePortPressed[0] & 0x820)) {
        playSelectionSound(1, 0);
        gMapPhase = 1;
        gMapAction = 1;
    }
    if (!gMapPhase && (gScorePortPressed[0] & 0x5000)) {
        playSelectionSound(0, 0);
        gMapPhase = 5;
    } else if (gMapPhase == 5 && (gScorePortPressed[0] & 0xF050)) {
        playSelectionSound(0, 0);
        gMapPhase = 0;
    }
    if (!task->state[3]) {
        if (gSelectionMapSiteStatus[*gMapTarget] == 4 || gSelectionMapSiteStatus[*gMapTarget] == 3)
            task->visible = (gSelectionFrames >> 2) & 1;
        else task->visible = 1;
        if (gMapPhase) task->visible = 0;
        count = gMapEdges[*gMapSource].count;
        if (!gMapPhase && (gScorePortPressed[0] & 0x2000)) {
            playSelectionSound(0, 2);
            gMapTargetChanged = 1;
            for (i = gMapRouteIndex + 1; i != gMapRouteIndex; i++) {
                if (i >= count) i = 1;
                NEXT_SITE();
            }
        }
        if (!gMapPhase && (gScorePortPressed[0] & 0x8000)) {
            playSelectionSound(0, 1);
            gMapTargetChanged = 1;
            for (i = gMapRouteIndex - 1; i != gMapRouteIndex; i--) {
                if (i <= 0) i = count - 1;
                NEXT_SITE();
            }
        }
        site = gMapEdges[*gMapSource].site[gMapRouteIndex];
        status = gSelectionMapSiteStatus[site];
        task->state[0] = gSelectionMapSites[site].position.x;
        task->state[1] = gSelectionMapSites[site].position.y;
        *gMapTarget = site;
        gMapRouteDirty = 0;
        if (gMapTargetChanged) updateMapRoutes();
        if (!gMapPhase && (gScorePortPressed[0] & 0x820) && gMapPointerTarget->flags == 1) {
            if (*gMapTarget != *gMapSource) playSelectionSound(1, 0);
            gMapRouteIndex = 0;
            if ((gSelectionState->progress[4] & 0x20000) && (gScorePortPressed[0] & 0x800) &&
                *gMapTarget && *gMapTarget != *gMapSource)
                status = 4;
            switch (status) {
            case 3:
            case 4:
                gMapSelection = 1;
                gMapRouteIndex = 0;
                task->state[3] = 1;
                break;
            case 6:
            case 7:
                gMapSelection = 2;
                *gMapSource = site;
                gMapSiteIndex = gSelectionMapSites[*gMapSource].index;
                gMapSourceChanged = 1;
                break;
            }
        }
    }
    g->position.x = task->state[0] + gMapOffsetX;
    g->position.y = task->state[1] + gMapOffsetY;
    if (gMapPhase == 1 || gMapPhase == 2) {
        gMapRouteIndex = 0;
        destroyMenuGroup(task);
    }
}
