#include "gpu.h"

extern volatile u32 *gGpuDataPort, *gGpuControlPort, *gGpuDmaAddress, *gGpuDmaBlock, *gGpuDmaControl;
void gpuStartTimeout(void);
int gpuCheckTimeout(void);

int gpuLoadRect(GpuRect *area, u32 *data) {
    GpuRect r;
    int count, blocks, rest, flag = 0; /* FAKE(dead): the alternate opcode preserves register allocation */
    gpuStartTimeout();
    r.x = area->x;
    r.y = area->y;
    r.w = area->w;
    r.h = area->h;
    r.w = r.w < 0 ? 0 : r.w > 1023 ? 1023 : r.w;
    r.h = r.h < 0 ? 0 : r.h > (gGpuType ? 1023 : 511) ? (gGpuType ? 1023 : 511) : r.h;
    count = (r.w * r.h + 1) / 2;
    if (count <= 0) return -1;
    rest = count % 16;
    blocks = count >> 4;
    while (!(*gGpuControlPort & 0x04000000))
        if (gpuCheckTimeout()) return -1;
    *gGpuControlPort = 0x04000000;
    *gGpuDataPort = 0x01000000;
    *gGpuDataPort = flag ? 0xb0000000 : 0xa0000000;
    *gGpuDataPort = *(u32 *)&r.x;
    *gGpuDataPort = *(u32 *)&r.w;
    while (rest--)
        *gGpuDataPort = *data++;
    if (blocks) {
        *gGpuControlPort = 0x04000002;
        *gGpuDmaAddress = (u32)data;
        *gGpuDmaBlock = (blocks << 16) | 16;
        *gGpuDmaControl = 0x01000201;
    }
    return 0;
}
