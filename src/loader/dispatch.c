#include "gpu.h"
#include "cd.h"
#include "loader.h"

typedef struct {
    GpuDrawEnv draw;
    GpuDisplayEnv display;
} LoaderFrame;

typedef struct {
    volatile int program;
    char pad[0x1bc];
    int nextProgram;
} LoaderState;

int gLoaderTick = 0, gLoaderSyncTick = 0, gLoaderDone = 0;
LoaderState *gLoaderState = (LoaderState *)0x80010000;
int gLoaderFrameCount;
extern LoaderFrame gLoaderFrames[];
extern LoaderFrame *gLoaderCurrentFrame;
extern u8 gLoaderColor[3];
extern LoaderTables gLoaderTablesA, gLoaderTablesB;
extern LoaderTables *gLoaderTables[2];

void initLoaderText(void);
void chooseLoaderScreen(void);
void updateLoaderScreen(void);
void updateLoaderActors(void);
void stopSoundCounter(u32);
int readSoundCounter(u32);
void ResetCallback(void);
void initLoader(void);
void readLoaderPad(void);
int updateLoaderResources(void);
void updateDiscQueue(void);
int VSync(int);
void stopSoundTick(void);
void closeSoundDriver(void);
void disableCounterIrq(u32);
void stopPadState(void);
int ResetGraph(int);
void StopCallback(void);

void initLoaderDisplay(void) {
    initLoaderText();
    chooseLoaderScreen();
}

void updateLoader(void) {
    updateLoaderScreen();
    updateLoaderActors();
}

void presentLoaderFrame(void) {
    u32 pad[4]; /* FAKE(pad): preserve the frame size */

    stopSoundCounter(0xf2000001);
    gLoaderFrames[gLoaderFrameIndex].draw.red = gLoaderColor[0];
    gLoaderFrames[gLoaderFrameIndex].draw.green = gLoaderColor[1];
    gLoaderFrames[gLoaderFrameIndex].draw.blue = gLoaderColor[2];
    PutDispEnv(&gLoaderCurrentFrame->display);
    PutDrawEnv(&gLoaderCurrentFrame->draw);
    gLoaderFrameCount++;
}

void beginLoaderFrame(void) {
    gLoaderFrameIndex = !gLoaderFrameIndex;
    gLoaderCurrentFrame = &gLoaderFrames[gLoaderFrameIndex];
    if (gLoaderFrameIndex == 0) {
        gLoaderActiveTables.first = gLoaderTablesA.first;
        gLoaderActiveTables.second = gLoaderTablesA.second;
        gLoaderActiveTables.third = gLoaderTablesA.third;
        gLoaderActiveTables.last = gLoaderTablesA.last;
    } else {
        gLoaderActiveTables.first = gLoaderTablesB.first;
        gLoaderActiveTables.second = gLoaderTablesB.second;
        gLoaderActiveTables.third = gLoaderTablesB.third;
        gLoaderActiveTables.last = gLoaderTablesB.last;
    }
    ClearOTagR(gLoaderActiveTables.first, 2);
    ClearOTagR(gLoaderActiveTables.second, 8);
    ClearOTagR(gLoaderActiveTables.third, 8);
    ClearOTagR(gLoaderActiveTables.last, 2);
}

void syncLoaderFrame(void) {
    DrawSyncCallback(0);
    gLoaderSyncTick = readSoundCounter(0xf2000001);
}

void drawLoaderTables(void) {
    LoaderTables *tables = gLoaderTables[gLoaderFrameIndex];
    DrawOTag(tables->first + 1);
    DrawOTag(tables->second + 7);
    DrawOTag(tables->third + 7);
    DrawOTag(tables->last + 1);
}

void loaderPreSyncHook(void) {
}

int main(void) {
    ResetCallback();
    initLoader();
    initLoaderDisplay();
    SetDispMask(1);
    do {
        beginLoaderFrame();
        readLoaderPad();
        updateLoader();
        gLoaderTick = readSoundCounter(0xf2000001);
        flushLoaderText();
        updateLoaderResources();
        updateDiscQueue();
        loaderPreSyncHook();
        DrawSync(0);
        VSync(0);
        presentLoaderFrame();
        drawLoaderTables();
    } while (!gLoaderDone);
    gLoaderState->program = gLoaderState->nextProgram;
    stopSoundTick();
    closeSoundDriver();
    disableCounterIrq(0xf2000001);
    CdSync(0, 0);
#ifdef REGION_EUR
    StopCallback();
    stopPadState();
    ResetGraph(3);
#else
    stopPadState();
    ResetGraph(3);
    StopCallback();
#endif
}
