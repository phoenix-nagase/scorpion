#include "selection_task.h"

extern short registerMenuCallback(void (*)());
extern unsigned *gSelectionMeshArchive, *gSelectionTextureArchive;
unsigned *gSelectionMeshes, *gSelectionTextures;
extern void removeExitingHangarGroup(SelectionTask *);
extern void removeStaleHangarGroup(SelectionTask *);
extern void updateHangarArrow(SelectionTask *);
extern void updateHangarBars(SelectionTask *);
extern void updateHangarPlane(SelectionTask *);
extern void updateHangarPosition(SelectionTask *);
short gHangarCallbackCC0;
short gHangarCallbackCC4;
short gHangarCallbackCC8;
short gHangarCallbackCD0;
short gHangarCallbackC38;
short gHangarCallbackC3C;

void registerHangarCallbacks(void) {
    gHangarCallbackCC0 = registerMenuCallback(removeExitingHangarGroup);
    gHangarCallbackCC4 = registerMenuCallback(removeStaleHangarGroup);
    gHangarCallbackCC8 = registerMenuCallback(updateHangarArrow);
    gHangarCallbackCD0 = registerMenuCallback(updateHangarBars);
    gHangarCallbackC38 = registerMenuCallback(updateHangarPlane);
    gHangarCallbackC3C = registerMenuCallback(updateHangarPosition);
    gSelectionMeshes = gSelectionMeshArchive + 1;
    gSelectionTextures = gSelectionTextureArchive + 1;
}
