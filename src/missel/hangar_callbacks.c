#include "selection_task.h"

extern short registerMenuCallback(void (*)());
extern unsigned *gSelectionMeshArchive, *gSelectionTextureArchive;
unsigned *gSelectionMeshes, *gSelectionTextures;
extern void func_800388E4(SelectionTask *);
extern void func_80038ADC(SelectionTask *);
extern void func_80038B14(SelectionTask *);
extern void func_80038910(SelectionTask *);
extern void func_800385F4(SelectionTask *);
extern void func_80038858(SelectionTask *);
short gHangarCallbackCC0;
short gHangarCallbackCC4;
short gHangarCallbackCC8;
short gHangarCallbackCD0;
short gHangarCallbackC38;
short gHangarCallbackC3C;

void registerHangarCallbacks(void) {
    gHangarCallbackCC0 = registerMenuCallback(func_800388E4);
    gHangarCallbackCC4 = registerMenuCallback(func_80038ADC);
    gHangarCallbackCC8 = registerMenuCallback(func_80038B14);
    gHangarCallbackCD0 = registerMenuCallback(func_80038910);
    gHangarCallbackC38 = registerMenuCallback(func_800385F4);
    gHangarCallbackC3C = registerMenuCallback(func_80038858);
    gSelectionMeshes = gSelectionMeshArchive + 1;
    gSelectionTextures = gSelectionTextureArchive + 1;
}
