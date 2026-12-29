#include "types.h"

volatile int *gMapSource, *gMapTarget;
int gMapLastRoute, gMapRouteDirty;
extern u8 gSelectionMapSiteStatus[], gSelectionMapLinkStatus[], gMapVisibleSites[18], gMapVisibleLinks[23];
typedef struct { u8 count, site[8], link[8], data[19]; } MapEdges;
extern MapEdges gMapEdges[];

#define CLEAR_ROUTES() \
    for (i = 0; i < 18; i++) gMapVisibleSites[i] = 0; \
    for (i = 0; i < 23; i++) gMapVisibleLinks[i] = 0

#define SHOW_ROUTES(slot) \
    count = gMapEdges[*slot].count; \
    for (i = 1; i < count; i++) { \
        register volatile int *pointer __asm__("$4") = slot; /* FAKE(asm): retain the route pointer */ \
        register int first __asm__("$2") = *pointer; register int second __asm__("$4") = *pointer; /* FAKE(asm): keep the two lookups live */ \
        u8 *from = &gMapEdges[first].site[i]; \
        u8 *to = &gMapEdges[second].link[i]; \
        site = *from; link = *to; \
        gMapVisibleSites[site] = gSelectionMapSiteStatus[site]; \
        gMapVisibleLinks[link] = gSelectionMapLinkStatus[link]; \
    }

void updateMapRoutes(void) {
    int mode, count, i;
    register int site __asm__("$4"), link __asm__("$5"); /* FAKE(asm): hold link in a1 */
    if (gSelectionMapSiteStatus[*gMapTarget] == 6 || gSelectionMapSiteStatus[*gMapTarget] == 7) mode = 1;
    else mode = 2;
    if (gMapLastRoute != mode || mode == 1) gMapRouteDirty = 1;
    gMapLastRoute = mode;
    if (gSelectionMapSiteStatus[*gMapTarget] == 6 || gSelectionMapSiteStatus[*gMapTarget] == 7) {
        CLEAR_ROUTES();
        SHOW_ROUTES(gMapTarget);
        SHOW_ROUTES(gMapSource);
    } else {
        CLEAR_ROUTES();
        SHOW_ROUTES(gMapSource);
    }
    gMapVisibleSites[*gMapSource] = gSelectionMapSiteStatus[*gMapSource];
}
