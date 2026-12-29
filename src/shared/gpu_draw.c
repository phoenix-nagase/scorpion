#include "gpu.h"

GpuDisplayEnv *GetDispEnv(GpuDisplayEnv *env) {
    *env = gCurrentDisplayEnv;
    return env;
}

int GetODE(void) {
    return gGpuDriver->readStatus() >> 31;
}

void SetTexWindow(u32 *packet, GpuRect *window) {
    ((u8 *)packet)[3] = 2;
    packet[1] = encodeTextureWindow(window);
    packet[2] = 0;
}

void SetDrawArea(u32 *packet, GpuRect *area) {
    ((u8 *)packet)[3] = 2;
    packet[1] = encodeAreaStart(area->x, area->y);
    packet[2] = encodeAreaEnd(area->x + area->w - 1, area->y + area->h - 1);
}

void SetDrawOffset(u32 *packet, s16 *offset) {
    ((u8 *)packet)[3] = 2;
    packet[1] = encodeOffset(offset[0], offset[1]);
    packet[2] = 0;
}

void SetDrawStp(u32 *packet, int check, int set) {
    ((u8 *)packet)[3] = 2;
    packet[1] = (check ? 0xE6000002 : 0xE6000000) | (set != 0);
    packet[2] = 0;
}

void SetDrawMode(u32 *packet, int dfe, int dtd, u16 page, GpuRect *window) {
    ((u8 *)packet)[3] = 2;
    packet[1] = encodeDrawMode(dfe, dtd, page);
    packet[2] = encodeTextureWindow(window);
}
