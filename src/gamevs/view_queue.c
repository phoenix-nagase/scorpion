#include "types.h"

extern void drawVsObjects(s32, int);
extern void drawWorldSprites(s32, int);
extern void func_8002A664(s32, int);
extern void gsClearOT(int, int, s32);

void queueVersusView(s32 arg0, int arg1) {
    gsClearOT(0, 0, arg0);
    drawVsObjects(arg0, arg1);
    drawWorldSprites(arg0, arg1);
    func_8002A664(arg0, arg1);
}
