#include "gpu.h"
#include "cd.h"
#include "loader.h"

typedef struct {
    volatile int program;
    char pad[0x1bc];
    int nextProgram;
} LoaderState;

extern int gLoaderTick, gLoaderDone;
extern LoaderState *gLoaderState;
void ResetCallback(void), StopCallback(void);
void initLoader(void), initLoaderDisplay(void), ExitCriticalSection(void);
void beginLoaderFrame(void), readLoaderPad(void), updateLoader(void);
int readSoundCounter(u32), updateLoaderResources(void), VSync(int);
void updateDiscQueue(void), loaderPreSyncHook(void);
void presentLoaderFrame(void), drawLoaderTables(void);
void stopSoundTick(void), closeSoundDriver(void), disableCounterIrq(u32);
void stopPadState(void);
int ResetGraph(int);

int main(void) {
    ResetCallback();
    initLoader();
    initLoaderDisplay();
    SetDispMask(1);
    ExitCriticalSection();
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
    StopCallback();
    stopPadState();
    ResetGraph(3);
}
