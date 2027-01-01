#include "gpu.h"

typedef struct {
    u32 *first, *second, *third, *last;
} LoaderTables;

typedef struct {
    GpuDrawEnv draw;
    GpuDisplayEnv display;
} LoaderFrame;

extern LoaderFrame gLoaderFrames[];
extern int gLoaderFrameCount;
int CdInit(int);
void initLoaderPad(void);
void InitGeom(void);
void initGameSoundRegisters(void);
int SetVideoMode(int);
void ResetGraph(int);
void SetGraphDebug(int);
void gsSetGeometryOffset(int, int);
void gsSetGeometryScreen(int);
void SetDefDrawEnv(GpuDrawEnv *, int, int, int, int);
void SetDefDispEnv(GpuDisplayEnv *, int, int, int, int);
int setSoundCounter(int, u16, unsigned);
int startSoundCounter(int);

extern u32 gLoaderFirstTags[][2], gLoaderSecondTags[][8], gLoaderThirdTags[][8], gLoaderLastTags[][2];
extern LoaderTables gLoaderTablesA, gLoaderTablesB;
LoaderFrame *gLoaderCurrentFrame;
LoaderTables *gLoaderTables[2];
int gLoaderFrameIndex;
/* ALIAS: this unit accesses the four active table fields as individual GP symbols. */
u32 *gLoaderActiveTables, *gLoaderActiveSecond, *gLoaderActiveThird, *gLoaderActiveLast;

void ClearOTag(u32 *, int);
void setMasterVolume(int, int);
void setSoundMix(int, int, int);
void setInputVolume(int, int, int);
void setLoaderSpuMode(int);
void resetLoaderActors(void);

void initLoaderDevices(void) {
    CdInit(0);
    initLoaderPad();
    InitGeom();
    initGameSoundRegisters();
}

void initLoaderScreen(void) {
#ifdef REGION_EUR
    SetVideoMode(1);
#else
    SetVideoMode(0);
#endif
    ResetGraph(0);
    SetGraphDebug(0);
    gsSetGeometryOffset(160, 88);
    gsSetGeometryScreen(256);
    SetDefDrawEnv(&gLoaderFrames[0].draw, 0, 64, 320, 208);
    SetDefDrawEnv(&gLoaderFrames[1].draw, 0, 272, 320, 208);
    SetDefDispEnv(&gLoaderFrames[1].display, 0, 64, 320, 240);
    SetDefDispEnv(&gLoaderFrames[0].display, 0, 272, 320, 240);
#ifdef REGION_EUR
    gLoaderFrames[0].display.screen.x = 2;
    gLoaderFrames[0].display.screen.y = 59;
    gLoaderFrames[0].display.screen.h = 208;
    gLoaderFrames[1].display.screen.x = 2;
    gLoaderFrames[1].display.screen.y = 59;
    gLoaderFrames[1].display.screen.h = 208;
#else
    gLoaderFrames[0].display.screen.x = -1;
    gLoaderFrames[0].display.screen.y = 32;
    gLoaderFrames[0].display.screen.h = 208;
    gLoaderFrames[1].display.screen.x = -1;
    gLoaderFrames[1].display.screen.y = 32;
    gLoaderFrames[1].display.screen.h = 208;
#endif
    gLoaderFrameCount = 0;
    setSoundCounter(0xF2000001, 880, 0);
    startSoundCounter(0xF2000001);
}

void initLoaderTables(void) {
    unsigned i;

    for (i = 0; i < 2; i++) {
        ClearOTag(gLoaderFirstTags[i], 2);
        ClearOTag(gLoaderSecondTags[i], 8);
        ClearOTag(gLoaderThirdTags[i], 8);
        ClearOTag(gLoaderLastTags[i], 2);
    }
    gLoaderTablesA.first = gLoaderFirstTags[0];
    gLoaderTablesA.second = gLoaderSecondTags[0];
    gLoaderTablesA.third = gLoaderThirdTags[0];
    gLoaderTablesA.last = gLoaderLastTags[0];
    gLoaderTablesB.first = gLoaderFirstTags[1];
    gLoaderTablesB.second = gLoaderSecondTags[1];
    gLoaderTablesB.third = gLoaderThirdTags[1];
    gLoaderTablesB.last = gLoaderLastTags[1];
    gLoaderFrameIndex = 0;
    gLoaderCurrentFrame = gLoaderFrames;
    gLoaderTables[0] = &gLoaderTablesA;
    gLoaderTables[1] = &gLoaderTablesB;
    gLoaderActiveTables = gLoaderTablesA.first;
    gLoaderActiveSecond = gLoaderTablesA.second;
    gLoaderActiveThird = gLoaderTablesA.third;
    gLoaderActiveLast = gLoaderTablesA.last;
    gLoaderFrames[0].draw.clear = 1;
    gLoaderFrames[1].draw.clear = 1;
    gLoaderFrames[0].draw.red = 60;
    gLoaderFrames[0].draw.green = 120;
    gLoaderFrames[0].draw.blue = 120;
    gLoaderFrames[1].draw.red = 60;
    gLoaderFrames[1].draw.green = 120;
    gLoaderFrames[1].draw.blue = 120;
    gLoaderFrames[0].draw.red = 0;
    gLoaderFrames[0].draw.green = 0;
    gLoaderFrames[0].draw.blue = 0;
    gLoaderFrames[1].draw.red = 0;
    gLoaderFrames[1].draw.green = 0;
    gLoaderFrames[1].draw.blue = 0;
    PutDispEnv(&gLoaderFrames[1].display);
    PutDrawEnv(&gLoaderFrames[1].draw);
    PutDispEnv(&gLoaderFrames[0].display);
    PutDrawEnv(&gLoaderFrames[0].draw);
    setMasterVolume(127, 127);
    setSoundMix(0, 0, 1);
    setInputVolume(0, 127, 127);
    setLoaderSpuMode(0);
}

void initLoader(void) {
    initLoaderDevices();
    initLoaderScreen();
    initLoaderTables();
    resetLoaderActors();
}
