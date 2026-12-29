#include "gpu.h"

GpuDrawEnv *SetDefDrawEnv(GpuDrawEnv *env, int x, int y, int w, int h) {
    env->clip.x = x;
    env->offsetX = x;
    env->clip.y = y;
    env->offsetY = y;
    env->clip.w = w;
    env->clip.h = h;
    env->textureWindow.h = env->textureWindow.w = env->textureWindow.y = env->textureWindow.x = 0;
    env->blue = env->green = env->red = 0;
    env->dither = 1;
    env->drawToDisplay = h != 480;
    env->page = GetTPage(0, 0, 640, 0);
    env->clear = 0;
    return env;
}

GpuDisplayEnv *SetDefDispEnv(GpuDisplayEnv *env, int x, int y, int w, int h) {
    env->display.x = x;
    env->display.y = y;
    env->display.w = w;
    env->display.h = h;
    env->screen.h = env->screen.w = env->screen.y = env->screen.x = 0;
    env->interlace = env->rgb24 = 0;
    env->pad[0] = env->pad[1] = 0;
    return env;
}
