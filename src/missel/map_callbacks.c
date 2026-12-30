#include "selection_task.h"

extern short registerMenuCallback(void (*)());
extern void updateMapSite(SelectionTask *);
extern void updateMapLink(SelectionTask *);
extern void updateMapRoute(SelectionTask *);
extern void updateMapFocus(SelectionTask *);
extern void updateMapFlight(SelectionTask *);
extern void updateMapReward(SelectionTask *);
extern void updateMapPanel(SelectionTask *);
extern void updateMapTiles(SelectionTask *);
extern void updateMapLayer(SelectionTask *);
extern void updateMapMenu(SelectionTask *);
extern void updateMapPointer(SelectionTask *);
extern void updateMapPopup(SelectionTask *);
extern void updateMapPulse(SelectionTask *);
short gMapCallbackAF8;
short gSelectionMapBaseId;
short gSelectionMapMarkerId;
short gSelectionMapSiteId;
short gSelectionMapLinkId;
short gSelectionMapCursorId;
short gSelectionMapArrowId;
short gMapCallbackAF0;
short gMapLabelId;
short gMapCallbackB34;
short gMapCallbackAE0;
short gMapCallbackB44;
short gMapCallbackB3C;
short gMapCallbackB00;
short gMapPopupId;
short gMapCallbackB88;

void registerMapCallbacks(void) {
    gMapCallbackAF8 = registerMenuCallback(updateMapSite);
    gSelectionMapBaseId = registerMenuCallback(updateMapSite);
    gSelectionMapMarkerId = registerMenuCallback(updateMapSite);
    gSelectionMapSiteId = registerMenuCallback(updateMapSite);
    gSelectionMapLinkId = registerMenuCallback(updateMapLink);
    gSelectionMapCursorId = registerMenuCallback(updateMapRoute);
    gSelectionMapArrowId = registerMenuCallback(updateMapFocus);
    gMapCallbackAF0 = registerMenuCallback(updateMapFlight);
    gMapLabelId = registerMenuCallback(updateMapReward);
    gMapCallbackB34 = registerMenuCallback(updateMapPanel);
    gMapCallbackAE0 = registerMenuCallback(updateMapTiles);
    gMapCallbackB44 = registerMenuCallback(updateMapLayer);
    gMapCallbackB3C = registerMenuCallback(updateMapMenu);
    gMapCallbackB00 = registerMenuCallback(updateMapPointer);
    gMapPopupId = registerMenuCallback(updateMapPopup);
    gMapCallbackB88 = registerMenuCallback(updateMapPulse);
}
