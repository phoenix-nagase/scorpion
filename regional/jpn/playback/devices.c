#include "gpu.h"

typedef struct {
    GpuDrawEnv draw;
    GpuDisplayEnv display;
} LoaderFrame;

extern LoaderFrame gLoaderFrames[];
/* ALIAS: explicit draw and display field labels avoid a shared base register. */
extern GpuDrawEnv gLoaderDraw0, gLoaderDraw1;
extern GpuDisplayEnv gLoaderDisplay0, gLoaderDisplay1;
extern int gLoaderFrameCount;
int CdInit(int);
void initLoaderPad(void);
void InitGeom(void);
void initGameSoundRegisters(void);
void ResetGraph(int);
void SetGraphDebug(int);
void gsSetGeometryOffset(int, int);
void gsSetGeometryScreen(int);
void SetDefDrawEnv(GpuDrawEnv *, int, int, int, int);
void SetDefDispEnv(GpuDisplayEnv *, int, int, int, int);
int setSoundCounter(int, u16, unsigned);
int startSoundCounter(int);

void initLoaderDevices(void) {
    CdInit(0);
    initLoaderPad();
    ResetGraph(0);
    SetGraphDebug(0);
    InitGeom();
    initGameSoundRegisters();
}

void initLoaderScreen(void) {
    gsSetGeometryOffset(160, 88);
    gsSetGeometryScreen(256);
    SetDefDrawEnv(&gLoaderDraw0, 0, 64, 320, 208);
    SetDefDrawEnv(&gLoaderDraw1, 0, 272, 320, 208);
    SetDefDispEnv(&gLoaderDisplay1, 0, 64, 320, 240);
    SetDefDispEnv(&gLoaderDisplay0, 0, 272, 320, 240);
    gLoaderFrames[0].display.screen.x = 0;
    gLoaderFrames[0].display.screen.y = 32;
    gLoaderFrames[1].display.screen.x = 0;
    gLoaderFrames[1].display.screen.y = 32;
    gLoaderFrameCount = 0;
    setSoundCounter(0xF2000001, 880, 0);
    startSoundCounter(0xF2000001);
}
