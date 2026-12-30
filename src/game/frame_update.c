#include "types.h"

extern void queueMissionScene(void);
extern void updateFlightCamera(void);
extern void drawPlayerModel(void);
extern void placeTerrain(void);
extern void updateEngineSound(void);
extern void projectFlightObjects(void);
extern void updateStagePalettes(void);
extern void updateSmallObjects(void);
extern void findAimTarget(void);
extern void drawFlightHud(void);
extern s32 gsActiveBuffer(void);
extern void gsSetWorkBase(void *);
extern void tickCueTimer(void);
extern void updateDiscTrack(void);
extern void updateEffects(void);
extern void updateObjects(void);
extern void updatePlayerFlight(int);
extern u8 D_800948E4;
extern s32 D_8009DB8C;
extern s32 D_8009DB98;
extern u8 D_8009F240;
extern u8 D_8009F26C;
u8 gFlightPackets[2][0x20000];
extern void *gSceneTable;
extern void *gAimTable;
extern int *gFlightObjects[];
extern void *gGlyphOrderTable;
extern unsigned char gTextOrderTables;
extern s32 gTextTableIndex;
extern s32 gViewMode;
extern s32 gWingmanEnabled;

void updateMissionFrame(void) {
    s32 buffer;
    s32 stride;
    int i;

    if (((*(int *)((char *)&D_800948E4 + 0x0)) != 0) && ((*(int *)((char *)&D_800948E4 - 0xC)) < 0x10) && ((*(int *)((char *)&D_800948E4 - 0x30)) == 0)) {
        gWingmanEnabled = 1;
    } else {
        gWingmanEnabled = 0;
    }
    updateStagePalettes();
    updatePlayerFlight(0);
    for (i = 0; i < 64;) {
        int *obj = gFlightObjects[i];
        i++;
        obj[5] = -1;
    }
    findAimTarget();
    updateObjects();
    updateSmallObjects();
    updateEffects();
    updateFlightCamera();
    placeTerrain();
    projectFlightObjects();
    updateEngineSound();
    tickCueTimer();
    D_8009DB8C = 0xA0;
    D_8009DB98 = 0x168;
    buffer = gsActiveBuffer();
    gTextTableIndex = buffer;
    gsSetWorkBase(gFlightPackets[buffer]);
    stride = gTextTableIndex * 0x14;
    gAimTable = stride + &gTextOrderTables;
    gSceneTable = stride + &D_8009F240;
    gGlyphOrderTable = stride + &D_8009F26C;
    queueMissionScene();
    if (gViewMode == 1) {
        drawPlayerModel();
    }
    drawFlightHud();
    updateDiscTrack();
}
