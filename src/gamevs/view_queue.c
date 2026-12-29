#include "types.h"

extern void func_80028E8C(s32, int);
extern void func_8002997C(s32, int);
extern void func_8002A664(s32, int);
extern void gsClearOT(int, int, s32);

void queueVersusView(s32 arg0, int arg1) {
    gsClearOT(0, 0, arg0);
    func_80028E8C(arg0, arg1);
    func_8002997C(arg0, arg1);
    func_8002A664(arg0, arg1);
}
