#include "gpu.h"

void SetDrawEnv(void *out, GpuDrawEnv *env) {
    u32 *packet = (u32 *)out;
    int i;
    GpuRect r;
    packet[1] = encodeAreaStart(env->clip.x, env->clip.y);
    packet[2] = encodeAreaEnd(env->clip.w + env->clip.x - 1, env->clip.y + env->clip.h - 1);
    packet[3] = encodeOffset(env->offsetX, env->offsetY);
    packet[4] = encodeDrawMode(env->drawToDisplay, env->dither, env->page);
    packet[5] = encodeTextureWindow(&env->textureWindow);
    packet[6] = 0xe6000000;
    i = 7;
    if (env->clear) {
        r.x = env->clip.x;
        r.y = env->clip.y;
        r.w = env->clip.w;
        r.h = env->clip.h;
        r.w = r.w < 0 ? 0 : r.w > 1023 ? 1023 : r.w;
        r.h = r.h < 0 ? 0 : r.h > (gGpuType ? 1023 : 511) ? (gGpuType ? 1023 : 511) : r.h;
        if ((r.x & 63) || (r.w & 63)) {
            r.x -= env->offsetX;
            r.y -= env->offsetY;
            packet[i++] = 0x60000000 | (env->blue << 16) | (env->green << 8) | env->red;
            packet[i++] = *(u32 *)&r.x;
            packet[i++] = *(u32 *)&r.w;
            r.x += env->offsetX;
            r.y += env->offsetY;
        } else {
            packet[i++] = 0x02000000 | (env->blue << 16) | (env->green << 8) | env->red;
            packet[i++] = *(u32 *)&r.x;
            packet[i++] = *(u32 *)&r.w;
        }
    }
    ((u8 *)packet)[3] = i - 1;
}
