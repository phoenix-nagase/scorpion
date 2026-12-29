#include "gpu.h"
#include "scene.h"

extern void CdInit(int); /* PROTO: this caller passes zero to the parameterless initializer */
extern void initPadBuffers(void);
extern void func_80056DC8(void);
extern void func_800609AC(void);
extern void func_80040088(void);

void initSelectionDevices(void) {
    CdInit(0);
    initPadBuffers();
    func_80056DC8();
    func_800609AC();
    func_80040088();
}

extern void func_800410E4(int);
extern int SetGraphDebug(int);
extern void func_80045CA4(int, int, int, int, int);
extern void func_800483A8(int, int, int, int);
extern short gSelectionDisplayMode;
extern void func_80047588(void);
extern void func_80040E24(int, int, int);
extern void func_80040EF8(int);
extern void func_8004B5CC(int, int, SelectionOT *);
extern void func_800460F4(int, int, int, SelectionOT *);
extern void func_8004A114(SelectionOT *);
extern void func_80060584(int);
extern void func_8004BCE4(void);

int gSelectionFrame = 0;

void initSelectionDisplay(void) {
    func_800410E4(0);
    SetGraphDebug(0);
    func_80045CA4(640, 480, 1, 1, 0);
    func_800483A8(0, 0, 0, 0);
    gSelectionDisplayMode = 2;
    func_80047588();
    func_80040E24(0xF2000001, 2400, 8192);
    func_80040EF8(0xF2000001);
    gSelectionFrame = 0;
    gSelectionSmallTable[0].depth = 4;
    gSelectionSmallTable[0].tags = gSelectionSmallTags[0];
    gSelectionSmallTable[1].depth = 4;
    gSelectionSmallTable[1].tags = gSelectionSmallTags[1];
    func_8004B5CC(0, 0, &gSelectionSmallTable[0]);
    func_8004B5CC(0, 0, &gSelectionSmallTable[1]);
    func_800460F4(1, 1, 1, &gSelectionSmallTable[0]);
    func_800460F4(1, 1, 1, &gSelectionSmallTable[1]);
    func_8004A114(&gSelectionSmallTable[0]);
    DrawSync(0);
    func_80060584(0);
    func_8004BCE4();
    func_8004A114(&gSelectionSmallTable[1]);
    DrawSync(0);
    func_80060584(0);
    func_8004BCE4();
}
