#include "cd.h"
#include "loader.h"

typedef struct {
    u8 draw[25];
    u8 r, g, b;
    u8 packets[64];
    u8 display[20];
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

void func_80024424(void);
void func_80024E10(void);
void func_80026130(void);
void func_80027838(void);
void func_8002B614(u32);
void func_8002C258(void *);
void func_8002C100(void *);
void func_8002BFB0(u32 *, int);
void func_8002BAAC(int);
int func_8002B574(u32);
void func_8002C090(u32 *);
void ResetCallback(void);
void func_80026E3C(void);
void func_8002BB08(int);
void func_8002B2B4(void);
void func_80027B5C(void);
void func_800265E4(void);
void func_8002BB80(int);
void func_800385AC(int);
void func_80038F2C(void);
void func_80038FD0(void);
void func_8002B5E0(u32);
void func_800383FC(void);
void func_8002B6A8(int);
void StopCallback(void);

void initLoaderDisplay(void) {
    func_80024424();
    func_80024E10();
}

void updateLoader(void) {
    func_80026130();
    func_80027838();
}

void presentLoaderFrame(void) {
    u32 pad[4]; /* FAKE(pad): preserve the frame size */

    func_8002B614(0xf2000001);
    gLoaderFrames[gLoaderFrameIndex].r = gLoaderColor[0];
    gLoaderFrames[gLoaderFrameIndex].g = gLoaderColor[1];
    gLoaderFrames[gLoaderFrameIndex].b = gLoaderColor[2];
    func_8002C258(gLoaderCurrentFrame->display);
    func_8002C100(gLoaderCurrentFrame);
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
    func_8002BFB0(gLoaderActiveTables.first, 2);
    func_8002BFB0(gLoaderActiveTables.second, 8);
    func_8002BFB0(gLoaderActiveTables.third, 8);
    func_8002BFB0(gLoaderActiveTables.last, 2);
}

void syncLoaderFrame(void) {
    func_8002BAAC(0);
    gLoaderSyncTick = func_8002B574(0xf2000001);
}

void drawLoaderTables(void) {
    LoaderTables *tables = gLoaderTables[gLoaderFrameIndex];
    func_8002C090(tables->first + 1);
    func_8002C090(tables->second + 7);
    func_8002C090(tables->third + 7);
    func_8002C090(tables->last + 1);
}

void func_80024310(void) {
}

int main(void) {
    ResetCallback();
    func_80026E3C();
    initLoaderDisplay();
    func_8002BB08(1);
    do {
        beginLoaderFrame();
        func_8002B2B4();
        updateLoader();
        gLoaderTick = func_8002B574(0xf2000001);
        flushLoaderText();
        func_80027B5C();
        func_800265E4();
        func_80024310();
        func_8002BB80(0);
        func_800385AC(0);
        presentLoaderFrame();
        drawLoaderTables();
    } while (!gLoaderDone);
    gLoaderState->program = gLoaderState->nextProgram;
    func_80038F2C();
    func_80038FD0();
    func_8002B5E0(0xf2000001);
    CdSync(0, 0);
    func_800383FC();
    func_8002B6A8(3);
    StopCallback();
}
