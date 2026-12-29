#include "gpu.h"

extern GpuDisplayEnv *GetDispEnv(GpuDisplayEnv *);

void panMenuScreen(int x, int y) {
    GpuDisplayEnv env;
    GetDispEnv(&env);
    env.display.x = x >> 8;
    env.display.y = y >> 8;
    PutDispEnv(&env);
}
