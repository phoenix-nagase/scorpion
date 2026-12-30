#include "campaign.h"
#include "selection_transform.h"

extern CampaignState *gSelectionState;
extern int DrawSync(int), VSync(int);
extern u8 *gFileScratch, *gFileCursor, **gSelectionPartsA, **gSelectionPartsB;
extern u8 *unpackSelection(u8 *, u8 *);
extern void uploadSelectionTextures(u8 **, unsigned short);
extern short gSelectionSequence;
extern void setSequenceVolume(short, int, int), setSequencePlayback(short, int, int);
extern u8 gSelectionBackdrop[];
extern void initSelectionLabels(void), initSelectionPlaylist(void *);
extern int gSelectionMusicRequest, gSelectionMusicArgument;
extern SelectionTask *createMenuSpriteGroup(int, void *, int, void *);
extern SelectionTask *createMenuBoxGroup(int, void *, int, void *);
extern SelectionTask *attachMenuGroup(int, int, void *);
extern SelectionTask *gSelectionModelTask;
extern int gSelectionModelIds[], gSelectionAltModelIds[];
extern MissionModel gSelectionPlaneModels[], gSelectionAltPlaneModels[];
extern u8 gSelectionModelRoot[], gSelectionModelView[], gSelectionModelGroup[], gPlaneModelLink[];
extern void *gSelectionModelStorage, *gSelectionModelBuffer;
extern MissionMesh **gSelectionMeshes;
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


extern u8 gSelectionTextureBuffer[], gHangarModelLink[], gHangarPlaylist[];
extern u8 gHangarModelRoots[][76], gHangarModelGroups[][216], gHangarModelViews[][80];
extern SelectionTask *gHangarModelTasks[];
extern int gSelectionTextureIds[];
extern MissionModel gHangarModels[];
extern void *gSelectionModelEnd;
extern u8 **gSelectionTextures;
extern int gHangarTextureId, gHangarModelId;


int gStockLimit, gStockState, gStockMenuResult, gStockConfirm, gStockMotion, gStockAction, gStockPreviousAction;
int gStockDirection, gStockChanged, gStockTimer, gStockLastIndex, gStockIndex;
short gStockCallbackCE8, gStockCallbackCF4, gStockCallbackCF8, gStockCallbackCFC;
short gStockCallbackD00, gStockCallbackD04, gStockCallbackD34, gStockCallbackD38;
extern int gStockEntries[][3];
extern void buildStockList(void);
extern u8 gStockBaseGroup[], gStockBaseSprite[], gStockHeadingGroup[], gStockHeadingSprite[], gStockListGroup[], gStockListSprites[];
extern u8 gStockCursorGroup[], gStockArrowGroup[], gStockArrowSprite[], gStockGaugeGroup[], gStockGaugeSprite[], gStockPanelGroup[];
extern u8 gStockPanelIcons[], gStockBoxGroup[], gStockBoxShape[], gStockActionGroup[], gStockActionLeft[], gStockActionCenter[], gStockActionRight[], gStockPlaylist[];

#define ACTIVE gStockEntries[gStockIndex][1]

void initStockMenu(void) {
    u8 *images[4];
    int i;
    register int index __asm__("$3"), progress __asm__("$2"); /* FAKE(asm): keep campaign fields in load order */
    register volatile CampaignState *state __asm__("$4"); /* FAKE(asm): keep state live */
    SelectionTask *task;
    DrawSync(0);
    VSync(0);
    gFileCursor = gFileScratch;
    IMAGE(0, 4);
    IMAGE(1, 5);
    IMAGE(2, 6);
    IMAGE(3, 13);
    UPLOAD(4);
    IMAGE(0, 3);
    IMAGE(1, 15);
    IMAGE(2, 2);
    UPLOAD(3);
    __asm__(""); /* FAKE(asm): keep stock setup after texture uploads */
    state = gSelectionState;
    gStockLimit = 8;
    index = state->index;
    progress = state->progress[4];
    __asm__("" : : "r"(index), "r"(progress), "r"(state) : "memory", "$19"); /* FAKE(asm): sample campaign before initializing state */
    gStockState = 0;
    gStockMenuResult = 0;
    gStockConfirm = 0;
    gStockMotion = 0;
    gStockAction = 1;
    gStockPreviousAction = 0;
    gStockDirection = 0;
    gStockChanged = 0;
    gStockTimer = 0;
    gStockLastIndex = 0;
    gStockIndex = index;
    __asm__(""); /* FAKE(asm): keep progress test after assignment */
    if (progress & 0x40000) gStockLimit = 16;
    buildStockList();
    task = createMenuSpriteGroup(gStockCallbackCE8, gStockBaseGroup, 1, gStockBaseSprite);
    task->priority = 10;
    task->state[0] = 1;
    task = createMenuSpriteGroup(gStockCallbackCE8, gStockHeadingGroup, 1, gStockHeadingSprite);
    task->priority = 10;
    task->state[0] = 1;
    task = createMenuSpriteGroup(gStockCallbackCE8, gStockListGroup, 10, gStockListSprites);
    task->priority = 10;
    task->state[0] = 1;
    createMenuSpriteGroup(gStockCallbackCE8, gStockCursorGroup, 1, gStockBaseSprite)->priority = 20;
    task = createMenuSpriteGroup(gStockCallbackCF4, gStockArrowGroup, 1, gStockArrowSprite);
    task->state[0] = 0;
    task->priority = 15;
    task = createMenuSpriteGroup(gStockCallbackCF4, gStockArrowGroup, 1, gStockArrowSprite);
    task->state[0] = 1;
    task->priority = 15;
    for (i = 0; i < 5; i++) {
        task = createMenuSpriteGroup(gStockCallbackCFC, gStockGaugeGroup, 1, gStockGaugeSprite);
        task->state[0] = i;
        task->priority = 15;
    }
    if (!(gSelectionState->progress[4] & 0x40000)) {
        createMenuSpriteGroup(gStockCallbackD00, gStockPanelGroup, 8, gStockPanelIcons);
        createMenuBoxGroup(gStockCallbackD04, gStockBoxGroup, 1, gStockBoxShape);
    }
    task = createMenuSpriteGroup(gStockCallbackCF8, gStockActionGroup, 1, gStockActionLeft);
    task->priority = 4;
    task->state[0] = 0;
    task = createMenuSpriteGroup(gStockCallbackCF8, gStockActionGroup, 1, gStockActionCenter);
    task->priority = 4;
    task->state[0] = 1;
    task = createMenuSpriteGroup(gStockCallbackCF8, gStockActionGroup, 1, gStockActionRight);
    task->priority = 4;
    task->state[0] = 2;
    __asm__("" ::: "memory"); /* FAKE(asm): keep image loading separate */
    images[2] = gSelectionTextureBuffer;
    unpackSelection(gSelectionTextures[gHangarTextureId], images[2]);
    uploadSelectionTextures(&images[2], 1);
    DrawSync(0);
    unpackSelection(gSelectionTextures[gSelectionTextureIds[0]], gSelectionTextureBuffer);
    uploadSelectionTextures(&images[2], 1);
    DrawSync(0);
    for (i = 0; i < 3; i++) if (gHangarModelId != -1)
        linkMissionModels(gSelectionMeshes[gHangarModelId], &gHangarModels[i]);
    for (i = 0; i < 23; i++) if (gSelectionModelIds[i]!=-1)
        linkMissionModels(gSelectionMeshes[gSelectionModelIds[i]], &gSelectionPlaneModels[i]);
    gSelectionModelStorage = gSelectionModelBuffer;
    for (i = 0; i < 3; i++)
        gSelectionModelStorage = processMissionModels(1, &gHangarModels[i], gSelectionModelStorage);
    gSelectionModelEnd = processMissionModels(1, gSelectionPlaneModels, gSelectionModelStorage);
    for (i = 0; i < 3; i++) {
        initMenuTransform(gHangarModelRoots[i]);
        initMenuModel(gHangarModelGroups[i]);
        bindMenuModel(gHangarModelRoots[i], &gHangarModels[i], gHangarModelViews[i]);
        linkMenuModels(gHangarModelGroups[i], 1, gHangarModelRoots[i], gHangarModelLink);
        gHangarModelTasks[i] = attachMenuGroup(gStockCallbackD38, 1, gHangarModelGroups[i]);
        gHangarModelTasks[i]->state[0] = i;
        gHangarModelTasks[i]->priority = 40;
    }
    initMenuTransform(gSelectionModelRoot);
    initMenuModel(gSelectionModelGroup);
    linkMissionModels(gSelectionMeshes[gSelectionModelIds[ACTIVE]], &gSelectionPlaneModels[ACTIVE]);
    processMissionModels(1, &gSelectionPlaneModels[ACTIVE], gSelectionModelStorage);
    bindMenuModel(gSelectionModelRoot, &gSelectionPlaneModels[ACTIVE], gSelectionModelView);
    linkMenuModels(gSelectionModelGroup, 1, gSelectionModelRoot, gPlaneModelLink);
    gSelectionModelTask = attachMenuGroup(gStockCallbackD34, 1, gSelectionModelGroup);
    gSelectionModelTask->priority = 30;
    gSelectionLights[0].x = 80;
    gSelectionLights[0].y = 80;
    gSelectionLights[0].z = 100;
    gSelectionLights[0].r = 255;
    gSelectionLights[0].g = 255;
    gSelectionLights[0].b = 255;
    gsSetParallelLight(0, gSelectionLights);
    scaleMissionColor(0x755, 0x755, 0x755);


    gSelectionTransforms[0].p.y = -500;
    gSelectionTransforms[0].p.z = -152;
    gSelectionTransforms[0].a.x = -752;
    gSelectionTransforms[0].a.y = -558;
    gSelectionTransforms[0].a.z = -688;
    gSelectionBackdrop[0] = 48;
    gSelectionBackdrop[1] = 72;
    gSelectionBackdrop[2] = 44;
    gSelectionTransforms[0].p.x = (gStockIndex << 10) + 550;
    initSelectionPlaylist(gStockPlaylist);
    gSelectionMusicRequest = 2;
    gSelectionMusicArgument = 0;
}
