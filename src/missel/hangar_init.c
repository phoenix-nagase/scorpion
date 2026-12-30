#include "campaign.h"
#include "selection_transform.h"

extern volatile CampaignState *gSelectionState;
extern int DrawSync(int), VSync(int);
u8 *gFileScratch, *gFileCursor, **gSelectionPartsA, **gSelectionPartsB;
extern u8 *unpackSelection(u8 *, u8 *);
extern void uploadSelectionTextures(u8 **, unsigned short);
short gSelectionSequence;
extern void setSequenceVolume(short, int, int), setSequencePlayback(short, int, int);
extern u8 gSelectionBackdrop[];
extern void initSelectionLabels(void), initSelectionPlaylist(void *);
extern int gSelectionMusicRequest, gSelectionMusicArgument;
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


int gHangarState, gHangarAction, gHangarDirection, gHangarChanged, gHangarProgress, gHangarPrevious, gHangarIndex;
short gHangarCallbackCC0, gHangarCallbackCC8, gHangarCallbackCD0, gHangarCallbackC3C, gHangarCallbackC38;
extern u8 gHangarBaseGroup[], gHangarBaseSprite[], gHangarCaptionGroup[], gHangarCaption[], gHangarRowGroup[], gHangarRows[];
extern u8 gHangarSelectGroup[], gHangarSelectSprite[], gHangarArrowGroup[], gHangarArrowSprite[], gHangarMeterGroup[], gHangarMeter[];
extern u8 gSelectionTextureBuffer[], gHangarModelLink[], gHangarPlaylist[];
extern u8 gHangarModelRoots[][76], gHangarModelGroups[][216], gHangarModelViews[][80];
extern SelectionTask *gHangarModelTasks[];
extern int gSelectionTextureIds[];
extern MissionModel gHangarModels[];
extern void *gSelectionModelEnd;
u8 **gSelectionTextures;
int gHangarTextureId, gHangarModelId;

#define ACTIVE gSelectionState->ids[gHangarIndex]

void func_80038D30(void) {
    u8 *images[4];
    int i;
    SelectionTask *task;
    DrawSync(0);
    VSync(0);
    gFileCursor = gFileScratch;
    IMAGE(0, 3);
    IMAGE(1, 15);
    IMAGE(2, 17);
    IMAGE(3, 4);
    UPLOAD(4);
    gHangarState = 0;
    gHangarAction = 0;
    if (gSelectionState->index >= gSelectionState->count) gSelectionState->index = gSelectionState->count - 1;
    gHangarDirection = 0;
    gHangarChanged = 0;
    gHangarProgress = 0;
    gHangarPrevious = 0;
    gHangarIndex = gSelectionState->index;
    createMenuSpriteGroup(gHangarCallbackCC0, gHangarBaseGroup, 1, gHangarBaseSprite)->priority = 10;
    createMenuSpriteGroup(gHangarCallbackCC0, gHangarCaptionGroup, 1, gHangarCaption)->priority = 10;
    createMenuSpriteGroup(gHangarCallbackCC0, gHangarRowGroup, 10, gHangarRows)->priority = 10;
    createMenuSpriteGroup(gHangarCallbackCC0, gHangarSelectGroup, 1, gHangarSelectSprite)->priority = 20;
    task = createMenuSpriteGroup(gHangarCallbackCC8, gHangarArrowGroup, 1, gHangarArrowSprite);
    task->state[0] = 0;
    task->priority = 15;
    task = createMenuSpriteGroup(gHangarCallbackCC8, gHangarArrowGroup, 1, gHangarArrowSprite);
    task->state[0] = 1;
    task->priority = 15;
    for (i = 0; i < 5; i++) {
        task = createMenuSpriteGroup(gHangarCallbackCD0, gHangarMeterGroup, 1, gHangarMeter);
        task->state[0] = i;
        task->priority = 15;
    }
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
        gHangarModelTasks[i] = attachMenuGroup(gHangarCallbackC3C, 1, gHangarModelGroups[i]);
        gHangarModelTasks[i]->state[0] = i;
        gHangarModelTasks[i]->priority = 40;
    }
    initMenuTransform(gSelectionModelRoot);
    initMenuModel(gSelectionModelGroup);
    linkMissionModels(gSelectionMeshes[gSelectionModelIds[ACTIVE]], &gSelectionPlaneModels[ACTIVE]);
    processMissionModels(1, &gSelectionPlaneModels[ACTIVE], gSelectionModelStorage);
    bindMenuModel(gSelectionModelRoot, &gSelectionPlaneModels[ACTIVE], gSelectionModelView);
    linkMenuModels(gSelectionModelGroup, 1, gSelectionModelRoot, gPlaneModelLink);
    gSelectionModelTask = attachMenuGroup(gHangarCallbackC38, 1, gSelectionModelGroup);
    gSelectionModelTask->priority = 30;
    gSelectionLights[0].x = 80;
    gSelectionLights[0].y = 80;
    gSelectionLights[0].z = 100;
    gSelectionLights[0].r = 255;
    gSelectionLights[0].g = 255;
    gSelectionLights[0].b = 255;
    gsSetParallelLight(0, gSelectionLights);
    scaleMissionColor(0x755, 0x755, 0x755);

    gSelectionTransforms[0].p.y = -354;
    gSelectionTransforms[0].p.z = -352;
    gSelectionTransforms[0].a.x = -468;
    gSelectionTransforms[0].a.y = -402;
    gSelectionTransforms[0].a.z = -314;
    gSelectionBackdrop[0] = 32;
    gSelectionBackdrop[1] = 48;
    gSelectionBackdrop[2] = 72;
    gSelectionTransforms[0].p.x = (gHangarIndex << 10) + 320;
    initSelectionPlaylist(gHangarPlaylist);
    gSelectionMusicRequest = 2;
    gSelectionMusicArgument = 1;
}
