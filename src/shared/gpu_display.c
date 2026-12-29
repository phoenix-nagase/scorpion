#include "gpu.h"

extern int gGpuReverse;
extern char gPutDisplayFormat[];
int GetVideoMode(void);
int getDisplayStart(GpuRect *);

#define CLAMP(a,l,h) ((a) < (l) ? (l) : (a) > (h) ? (h) : (a))

GpuDisplayEnv *PutDispEnv(GpuDisplayEnv *env) {
    u32 mode = 0x8000000;
    int x1, y1, x2, y2;
    u32 start;
    if (gGpuDebug >= 2)
        gGpuPrintf(gPutDisplayFormat, env);
    if (gGpuType)
        start = ((env->display.y & 4095) << 12) | (getDisplayStart(&env->display) & 4095) | 0x5000000;
    else
        start = ((env->display.y & 511) << 10) | (env->display.x & 1023) | 0x5000000;
    gGpuDriver->writeControl(start);
    if (*(u32 *)&gCurrentDisplayEnv.screen.x != *(u32 *)&env->screen.x ||
        *(u32 *)&gCurrentDisplayEnv.screen.w != *(u32 *)&env->screen.w) {
        env->pad[0] = GetVideoMode();
        x1 = env->screen.x * 10 + 608;
        y1 = env->screen.y + 16;
        x2 = env->screen.w ? x1 + env->screen.w * 10 : x1 + 2560;
        y2 = env->screen.h ? y1 + env->screen.h : y1 + 240;
        x1 = CLAMP(x1,500,3290);
        x2 = CLAMP(x2,x1 + 80,3290);
        y1 = CLAMP(y1,0,env->pad[0] ? 310 : 254);
        y2 = CLAMP(y2,y1 + 1,env->pad[0] ? 312 : 256);
        gGpuDriver->writeControl(0x6000000 | ((x2 & 4095) << 12) | (x1 & 4095));
        gGpuDriver->writeControl(0x7000000 | ((y2 & 1023) << 10) | (y1 & 1023));
    }
    if (*(u32 *)&gCurrentDisplayEnv.interlace != *(u32 *)&env->interlace ||
        *(u32 *)&gCurrentDisplayEnv.display.x != *(u32 *)&env->display.x ||
        *(u32 *)&gCurrentDisplayEnv.display.w != *(u32 *)&env->display.w) {
        env->pad[0] = GetVideoMode();
        if (env->pad[0] == 1) mode |= 8;
        if (env->rgb24) mode |= 16;
        if (env->interlace) mode |= 32;
        if (gGpuReverse) mode |= 128;
        if (env->display.w <= 280) mode |= 0; /* FAKE(expr): retain the default display mode branch */
        else if (env->display.w <= 352) mode |= 1;
        else if (env->display.w <= 400) mode |= 64;
        else if (env->display.w <= 560) mode |= 2;
        else mode |= 3;
        if (env->display.h <= (env->pad[0] ? 288 : 256)) mode |= 0; /* FAKE(expr): retain the default display mode branch */
        else mode |= 36;
        gGpuDriver->writeControl(mode);
    }
    gCurrentDisplayEnv = *env;
    return env;
}
