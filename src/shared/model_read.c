#include "model.h"

int GetGraphDebug(void);
int bootPrintf(const char *, ...);
extern char gTimIdFormat[], gTimModeFormat[], gTimDataFormat[], gTmdMessage[], gTmdHeaderFormat[];
extern char gTmdVertexFormat[], gTmdNormalFormat[], gTmdPrimitiveFormat[];

int readTimHeader(u32 *src, TimImage *img) {
    u32 paletteSize;
    u32 pixelSize;
    if (*src++ != 16)
        return -1;
    img->mode = *src++;
    if (GetGraphDebug() == 2) bootPrintf(gTimIdFormat, 16);
    if (GetGraphDebug() == 2) bootPrintf(gTimModeFormat, img->mode);
    if (GetGraphDebug() == 2) bootPrintf(gTimDataFormat, src);
    if (img->mode & 8) {
        paletteSize = *src >> 2;
        img->palette = (GpuRect *)(src + 1);
        img->colors = src + 3;
        src += paletteSize;
    } else {
        paletteSize = 0;
        img->palette = 0;
        img->colors = 0;
    }
    pixelSize = (*src >> 2) + 2;
    img->rect = (GpuRect *)(src + 1);
    img->pixels = src + 3;
    return paletteSize + pixelSize;
}

typedef struct {
    u32 vertices, vertexCount, normals, normalCount, primitives, primitiveCount, scale;
} TmdObject;

int readTmdObject(u32 *src, int index, void **primitives, void **vertices, void **normals) {
    TmdObject *objects = (TmdObject *)(src + 3);
    if (GetGraphDebug() == 2) bootPrintf(gTmdMessage);
    if (GetGraphDebug() == 2) bootPrintf(gTmdHeaderFormat, src[0], src[1], src[2], index);
    if (GetGraphDebug() == 2) bootPrintf(gTmdVertexFormat, objects[index].vertices, objects[index].vertexCount);
    if (GetGraphDebug() == 2) bootPrintf(gTmdNormalFormat, objects[index].normals, objects[index].normalCount);
    if (GetGraphDebug() == 2) bootPrintf(gTmdPrimitiveFormat, objects[index].primitives, objects[index].primitiveCount);
    *vertices = (u8 *)objects + objects[index].vertices;
    *normals = (u8 *)objects + objects[index].normals;
    *primitives = (u8 *)objects + objects[index].primitives;
    return objects[index].primitiveCount;
}
