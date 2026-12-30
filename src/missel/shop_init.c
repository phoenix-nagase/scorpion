#include "campaign.h"
#include "selection_transform.h"

extern CampaignState *gSelectionState;
extern int DrawSync(int), VSync(int);
u8 *gFileScratch, *gFileCursor, **gSelectionPartsA, **gSelectionPartsB;
extern u8 *unpackSelection(u8 *, u8 *);
extern void uploadSelectionTextures(u8 **, unsigned short);
short gSelectionSequence;
extern void setSequenceVolume(short, int, int), setSequencePlayback(short, int, int);
extern u8 gSelectionBackdrop[];
extern void initSelectionLabels(void), initSelectionPlaylist(int);
extern int gSelectionMusicRequest, gSelectionMusicArgument;
int gShopState, gShopClock, gShopScriptState, gShopPhase, gShopChoice, gShopLock, gShopModeLocal;
int gShopExit, gShopPage, gShopPages, gShopWidgetIndex;
extern int gShopPageCounts[], gShopPlaylists[], gShopInventory[][3];
int *gShopScript, *gShopStage;
extern int *gShopNormalScripts[], *gShopAltScripts[], *gShopExtraScripts[], *gShopExtraAltScripts[], *gShopStageData[];
extern int gShopWidgetFlags[], gShopGrades[], gShopPrices[];
short gShopCallbackC90, gShopCallbackC94, gShopCallbackC98, gShopCallbackC9C, gShopCallbackCA0;
short gShopCallbackC74, gShopCallbackC78;
extern u8 gShopBaseGroup[], gShopBaseSprite[], gShopBoxGroup[], gShopBoxShape[], gShopPanelGroup[], gSelectionPriceFrame[];
extern u8 gShopTitleGroup[], gShopTitleSprite[], gShopStatusGroup[], gShopLockedSprite[], gShopEnabledSprites[];
extern SelectionTask *createMenuSpriteGroup(int, void *, int, void *);
extern SelectionTask *createMenuBoxGroup(int, void *, int, void *);
extern SelectionTask *attachMenuGroup(int, int, void *);
SelectionTask *gSelectionModelTask;
extern int gSelectionModelIds[], gSelectionAltModelIds[];
extern MissionModel gSelectionPlaneModels[], gSelectionAltPlaneModels[];
extern u8 gSelectionModelRoot[], gSelectionModelView[], gSelectionModelGroup[], gPlaneModelLink[];
void *gSelectionModelStorage, *gSelectionModelBuffer;
MissionMesh **gSelectionMeshes;
extern unsigned linkMissionModels(MissionMesh *, MissionModel *);
extern void *processMissionModels(unsigned, MissionModel *, void *);
extern void bindMenuModel(void *, MissionModel *, void *);
extern void initMenuTransform(void *), initMenuModel(void *), linkMenuModels(void *, int, void *, void *);
extern struct { int x, y, z; u8 r, g, b; } gSelectionLights[];
extern struct { SelectionVector p, v; SelectionAngles a; } gSelectionTransforms[];
extern void gsSetParallelLight(int, void *), scaleMissionColor(int, int, int);

#define IMAGE(i, n) images[i] = gFileCursor; gFileCursor = unpackSelection(gSelectionPartsA[n], gFileCursor)
#define UPLOAD(n) uploadSelectionTextures(images, n); DrawSync(0)
#define BACKDROP() gSelectionBackdrop[0] = 0; gSelectionBackdrop[1] = 0; gSelectionBackdrop[2] = 0

void func_800374CC(void) {
    u8 *images[4];
    unsigned i;
    register SelectionTask *parent __asm__("$18"); /* FAKE(asm): preserve parent across both box allocations */
    SelectionTask *task;
    BACKDROP();
    initSelectionLabels();
    setSequenceVolume(gSelectionSequence, 190, 190);
    setSequencePlayback(gSelectionSequence, 1, 0);
    DrawSync(0);
    VSync(0);
    gFileCursor = gFileScratch;
    IMAGE(0, 19);
    IMAGE(1, 13);
    IMAGE(2, 5);
    IMAGE(3, 17);
    UPLOAD(4);
    gFileCursor = gFileScratch;
    IMAGE(0, 11);
    IMAGE(1, 12);
    IMAGE(2, 16);
    UPLOAD(3);
    gFileCursor = gFileScratch;
    IMAGE(0, 2);
    IMAGE(1, 14);
    IMAGE(2, 9);
    IMAGE(3, 10);
    UPLOAD(4);
    gFileCursor = gFileScratch;
    IMAGE(0, 21);
    IMAGE(1, 22);
    UPLOAD(2);
    gFileCursor = gFileScratch;
    images[0] = gFileCursor;
    gFileCursor = unpackSelection(gSelectionPartsB[gSelectionState->field1A8*2-2], gFileCursor);
    images[1] = gFileCursor;
    gFileCursor = unpackSelection(gSelectionPartsB[gSelectionState->field1A8*2-1], gFileCursor);
    UPLOAD(2);
    gShopState = 0;
    gShopClock = 0;
    gShopScriptState = 0;
    gShopPhase = 0;
    gShopChoice = 1;
    gShopLock = 0;
    gShopModeLocal = 0;
    gShopExit = 0;
    gShopPage = 0;
    gShopPages = gShopPageCounts[gSelectionState->field1A8];
    if (!gShopPages || !gSelectionState->otherCount) gShopLock = 1;
    gShopWidgetIndex = 0;
    if (gSelectionState->field11C < 2) {
        if (!gSelectionState->field14C) gShopScript = gShopNormalScripts[gSelectionState->field1A8];
        else gShopScript = gShopAltScripts[gSelectionState->field1A8];
    } else {
        if (!gSelectionState->field14C) gShopScript = gShopExtraScripts[gSelectionState->field1A8];
        else gShopScript = gShopExtraAltScripts[gSelectionState->field1A8];
    }
    gShopStage = gShopStageData[gSelectionState->field1A8];
    for (i = 0; i < 32; i++) {
        gShopWidgetFlags[i] = -1;
        gShopGrades[i] = 0;
        gShopPrices[i] = 0;
    }
    parent = createMenuSpriteGroup(gShopCallbackC90, gShopBaseGroup, 1, gShopBaseSprite);
    parent->priority = 10;
    task = createMenuBoxGroup(gShopCallbackC94, gShopBoxGroup, 1, gShopBoxShape);
    task->priority = 20;
    task->state[0] = (int)parent;
    task->state[1] = 0;
    task = createMenuBoxGroup(gShopCallbackC94, gShopBoxGroup, 1, gShopBoxShape);
    task->priority = 20;
    task->state[0] = (int)parent;
    task->state[1] = 1;
    task = createMenuSpriteGroup(gShopCallbackC98, gShopPanelGroup, 1, gSelectionPriceFrame);
    task->priority = 39;
    task = createMenuSpriteGroup(gShopCallbackC9C, gShopTitleGroup, 1, gShopTitleSprite);
    task->priority = 39;
    if (gShopLock) {
        task = createMenuSpriteGroup(gShopCallbackCA0, gShopStatusGroup, 1, gShopLockedSprite);
        task->priority = 40;
    } else {
        task = createMenuSpriteGroup(gShopCallbackCA0, gShopStatusGroup, 2, gShopEnabledSprites);
        task->priority = 40;
    }
    gSelectionLights[0].x = 80;
    gSelectionLights[0].y = 80;
    gSelectionLights[0].z = 100;
    gSelectionLights[0].r = 255;
    gSelectionLights[0].g = 255;
    gSelectionLights[0].b = 255;
    gsSetParallelLight(0, gSelectionLights);
    scaleMissionColor(0x755, 0x755, 0x755);
    gSelectionTransforms[0].p.x = 0;
    gSelectionTransforms[0].p.y = 0;
    gSelectionTransforms[0].p.z = -600;
    gSelectionTransforms[0].a.x = 0;
    gSelectionTransforms[0].a.y = 0;
    gSelectionTransforms[0].a.z = 0;
    for (i = 0; i < 23; i++) if (gSelectionModelIds[i]!=-1)
        linkMissionModels(gSelectionMeshes[gSelectionModelIds[i]], &gSelectionPlaneModels[i]);
    for (i = 0; i < 23; i++) if (gSelectionModelIds[i]!=-1)
        linkMissionModels(gSelectionMeshes[gSelectionAltModelIds[i]], &gSelectionAltPlaneModels[i]);
    initMenuTransform(gSelectionModelRoot);
    initMenuModel(gSelectionModelGroup);
    linkMissionModels(gSelectionMeshes[gSelectionAltModelIds[0]], gSelectionPlaneModels);
    gSelectionModelStorage = gSelectionModelBuffer;
    processMissionModels(1, gSelectionPlaneModels, gSelectionModelStorage);
    bindMenuModel(gSelectionModelRoot, gSelectionPlaneModels, gSelectionModelView);
    linkMenuModels(gSelectionModelGroup, 1, gSelectionModelRoot, gPlaneModelLink);
    gSelectionModelTask = attachMenuGroup(gShopCallbackC74, 1, gSelectionModelGroup);
    gSelectionModelTask->priority = 30;
    gSelectionModelTask = attachMenuGroup(gShopCallbackC78, 1, gSelectionModelGroup);
    gSelectionModelTask->priority = 31;
    BACKDROP();
    initSelectionPlaylist(gShopPlaylists[gSelectionState->field1A8]);
    gSelectionMusicRequest = 3;
    gSelectionMusicArgument = 0;
    if (gSelectionState->progress[4] & 0x100000)
        for (i = 0; i < 16; i++) gShopInventory[i][0] = 0;
}
