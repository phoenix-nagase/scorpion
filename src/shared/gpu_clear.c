#include "gpu.h"

extern u32 gClearPacket[], gRestorePacket[];
u32 gpuReadRegister(int);
void gpuDrawList(u32 *);

int gpuClearRect(GpuRect *area, u32 color) {
    GpuRect r;
    r.x = area->x;
    r.y = area->y;
    r.w = area->w;
    r.h = area->h;
    r.w = r.w < 0 ? 0 : r.w > 1023 ? 1023 : r.w;
    r.h = r.h < 0 ? 0 : r.h > (gGpuType ? 1023 : 511) ? (gGpuType ? 1023 : 511) : r.h;
    if ((r.x & 63) || (r.w & 63)) {
        gClearPacket[0] = 0x07000000 | ((u32)gRestorePacket & 0xffffff);
        gClearPacket[1] = 0xe3000000;
        gClearPacket[2] = 0xe4ffffff;
        gClearPacket[3] = 0xe5000000;
        gClearPacket[4] = 0xe6000000;
        gClearPacket[5] = 0x60000000 | (color & 0xffffff);
        gClearPacket[6] = *(u32 *)&r.x;
        gClearPacket[7] = *(u32 *)&r.w;
        gRestorePacket[0] = 0x03ffffff;
        gRestorePacket[1] = 0xe3000000 | gpuReadRegister(3);
        gRestorePacket[2] = 0xe4000000 | gpuReadRegister(4);
        gRestorePacket[3] = 0xe5000000 | gpuReadRegister(5);
    } else {
        gClearPacket[0] = 0x04ffffff;
        gClearPacket[1] = 0xe6000000;
        gClearPacket[2] = 0x02000000 | (color & 0xffffff);
        gClearPacket[3] = *(u32 *)&r.x;
        gClearPacket[4] = *(u32 *)&r.w;
    }
    gpuDrawList(gClearPacket);
    return 0;
}
