#include "gpu.h"

extern char gPutDrawFormat[];
extern GpuDrawEnv gCurrentDrawEnv;
void SetDrawEnv(void *packet, GpuDrawEnv *env);

GpuDrawEnv *PutDrawEnv(GpuDrawEnv *env) {
    if (gGpuDebug >= 2)
        gGpuPrintf(gPutDrawFormat, env);
    SetDrawEnv(env->packet, env);
    env->packet[0] |= 0xffffff;
    gGpuDriver->enqueue(gGpuDriver->draw, env->packet, 64, 0);
    gCurrentDrawEnv = *env;
    return env;
}

GpuDrawEnv *GetDrawEnv(GpuDrawEnv *env) {
    *env = gCurrentDrawEnv;
    return env;
}
