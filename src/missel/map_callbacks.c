#include "selection_task.h"

extern short registerMenuCallback(void (*)());
extern void func_8002FC0C(SelectionTask *);
extern void func_8002FE3C(SelectionTask *);
extern void func_8002F63C(SelectionTask *);
extern void func_8002EFA8(SelectionTask *);
extern void func_80030998(SelectionTask *);
extern void func_8002EA40(SelectionTask *);
extern void func_8002EC04(SelectionTask *);
extern void func_80030344(SelectionTask *);
extern void updateMapLayer(SelectionTask *);
extern void func_8002E4CC(SelectionTask *);
extern void updateMapPointer(SelectionTask *);
extern void updateMapPopup(SelectionTask *);
extern void func_8002E3DC(SelectionTask *);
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
    gMapCallbackAF8 = registerMenuCallback(func_8002FC0C);
    gSelectionMapBaseId = registerMenuCallback(func_8002FC0C);
    gSelectionMapMarkerId = registerMenuCallback(func_8002FC0C);
    gSelectionMapSiteId = registerMenuCallback(func_8002FC0C);
    gSelectionMapLinkId = registerMenuCallback(func_8002FE3C);
    gSelectionMapCursorId = registerMenuCallback(func_8002F63C);
    gSelectionMapArrowId = registerMenuCallback(func_8002EFA8);
    gMapCallbackAF0 = registerMenuCallback(func_80030998);
    gMapLabelId = registerMenuCallback(func_8002EA40);
    gMapCallbackB34 = registerMenuCallback(func_8002EC04);
    gMapCallbackAE0 = registerMenuCallback(func_80030344);
    gMapCallbackB44 = registerMenuCallback(updateMapLayer);
    gMapCallbackB3C = registerMenuCallback(func_8002E4CC);
    gMapCallbackB00 = registerMenuCallback(updateMapPointer);
    gMapPopupId = registerMenuCallback(updateMapPopup);
    gMapCallbackB88 = registerMenuCallback(func_8002E3DC);
}
