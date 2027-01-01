#include "types.h"
#include "campaign.h"

extern volatile CampaignState *gSelectionState;
extern int DrawSync(int), VSync(int);
extern u8 *gFileScratch, *gFileCursor, **gSelectionPartsA;
extern u8 *unpackSelection(u8 *, u8 *);
extern void uploadSelectionTextures(u8 **, unsigned short);
extern void updateMapRoutes(void), initSelectionLabels(void);
extern short gSelectionSequence;
extern void setSequenceVolume(short, int, int), setSequencePlayback(short, int, int);
extern u8 gSelectionBackdrop[];
int gMapPhase, gMapAction, gMapSelection, gMapSourceChanged, gMapTargetChanged, gMapRouteDirty, gMapMenuLock;
short gMapPanX, gMapSiteIndex, gMapOffsetX, gMapOffsetY;
volatile int *gMapSource, *gMapTarget;
volatile u8 *gMapFlags;
extern u8 gSelectionMapSiteStatus[], gMapVisibleSites[], gSelectionMapLinkStatus[], gMapVisibleLinks[];
typedef struct {
    u8 base, unlock, complete, count, sites[8], links[8], revealCount, reveals[7];
    short x, y, offsetX, offsetY;
} SiteDescription;
extern SiteDescription gMapSiteDescriptions[];

#define MAP_IMAGE(slot, index) \
    images[slot] = gFileCursor; \
    gFileCursor = unpackSelection(gSelectionPartsA[index], gFileCursor)

void initSelectionMap(void) {
    u8 *images[8];
    int i, j, count, site; unsigned status;
#ifdef REGION_EUR
    gSelectionBackdrop[0] = 0;
    gSelectionBackdrop[1] = 0;
    gSelectionBackdrop[2] = 0;
    initSelectionLabels();
#else
    DrawSync(0);
    VSync(0);
#endif
    gFileCursor = gFileScratch;
    MAP_IMAGE(0, 0);
    uploadSelectionTextures(images, 1);
    DrawSync(0);
    gFileCursor = gFileScratch;
    MAP_IMAGE(0, 1);
    MAP_IMAGE(1, 7);
    MAP_IMAGE(2, 8);
    MAP_IMAGE(3, 1);
    MAP_IMAGE(4, 13);
    MAP_IMAGE(5, 6);
    MAP_IMAGE(6, 4);
    MAP_IMAGE(7, 5);
    uploadSelectionTextures(images, 8);
    DrawSync(0);
    gFileCursor = gFileScratch;
    MAP_IMAGE(0, 20);
    uploadSelectionTextures(images, 1);
    DrawSync(0);
    gMapPhase = 0;
    gMapAction = 0;
    gMapSelection = 0;
    gMapPanX = 0;
    gMapSiteIndex = 0;
    gMapOffsetX = 0;
    gMapOffsetY = 0;
    gMapSourceChanged = 0;
    gMapTargetChanged = 0;
    gMapRouteDirty = 0;
    gMapMenuLock = 0;
    gMapFlags = gSelectionState->flags;
    gMapSource = &gSelectionState->field1A4;
    gMapTarget = &gSelectionState->field1A8;
    gSelectionState->field14C = 0;
    if (gSelectionState->progress[4] & 0x20000) {
        for (i = 1; i < 18; i++) gMapFlags[i] = 1;
    }
    gMapFlags[0] = 1;
    for (i = 1; i < 18; i++) {
        gSelectionMapSiteStatus[i] = 0;
        gMapVisibleSites[i] = 0;
    }
    gSelectionMapSiteStatus[0] = 1;
    for (i = 0; i < 18; i++) {
        if (gMapFlags[i]) {
            gSelectionMapSiteStatus[i] = gMapSiteDescriptions[i].complete;
            count = gMapSiteDescriptions[i].revealCount;
            for (j = 0; j < count; j++) {
                site = gMapSiteDescriptions[i].reveals[j];
                status = gMapSiteDescriptions[site].unlock;
                if (gSelectionMapSiteStatus[site] < status) gSelectionMapSiteStatus[site] = status;
            }
        } else {
            status = gMapSiteDescriptions[i].base;
            if (gSelectionMapSiteStatus[i] < status) gSelectionMapSiteStatus[i] = status;
        }
    }
    if (!gMapFlags[9]) gSelectionMapSiteStatus[14] = 0;
    if (!gMapFlags[16]) gSelectionMapSiteStatus[17] = 0;
    if (!gMapFlags[1]) gSelectionMapSiteStatus[2] = 0;
    if (!gMapFlags[2]) gSelectionMapSiteStatus[3] = 0;
    if (!gMapFlags[3]) gSelectionMapSiteStatus[4] = 0;
    if (!gMapFlags[13]) gSelectionMapSiteStatus[14] = 0;
    for (i = 0; i < 23; i++) {
        gSelectionMapLinkStatus[i] = 0;
        gMapVisibleLinks[i] = 0;
    }
    for (i = 0; i < 18; i++) {
        if (gSelectionMapSiteStatus[i] == 6 || gSelectionMapSiteStatus[i] == 7) {
            count = gMapSiteDescriptions[i].count;
            for (j = 0; j < count; j++) {
                site = gMapSiteDescriptions[i].sites[j];
                switch (gSelectionMapSiteStatus[site]) {
                case 3:
                case 4:
                    site = gMapSiteDescriptions[i].links[j];
                    if (site >= 0 && gSelectionMapLinkStatus[site] < 2) gSelectionMapLinkStatus[site] = 1;
                    break;
                case 5:
                    site = gMapSiteDescriptions[i].links[j];
                    if (site >= 0) gSelectionMapLinkStatus[site] = 3;
                    break;
                case 6:
                case 7:
                    site = gMapSiteDescriptions[i].links[j];
                    if (site >= 0) gSelectionMapLinkStatus[site] = 2;
                    break;
                }
            }
        }
    }
    updateMapRoutes();
    setSequenceVolume(gSelectionSequence, 127, 127);
    setSequencePlayback(gSelectionSequence, 1, 0);
    gSelectionBackdrop[0] = 0;
    gSelectionBackdrop[1] = 0;
    gSelectionBackdrop[2] = 0;
}
