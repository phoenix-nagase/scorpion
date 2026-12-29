#include "gpu.h"

int uploadMenuBlock(int *data, int format);

int uploadMenuTim(int *data) {
    int i = 0, format, result = 0;
    if (data[i++] != 16) return 0;
    if ((data[i] & 7) >= 4) return 0;
    format = data[i] & 3;
    if (data[i++] & 8) {
        i += uploadMenuBlock(data + i, 2) / 4;
        result |= 1;
        DrawSync(0);
    }
    if (uploadMenuBlock(data + i, format)) result |= 2;
    DrawSync(0);
    return result;
}

int uploadMenuBlock(int *data, int format) {
    int length = data[0];
    GpuRect rect;
    rect.x = ((u16 *)data)[2];
    rect.y = ((u16 *)data)[3];
    rect.w = ((u16 *)data)[4];
    rect.h = ((u16 *)data)[5];
    LoadImage(&rect, (u32 *)data + 3);
    return length;
}
