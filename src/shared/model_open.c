#include "model.h"

extern u32 *gTimCursor;
extern void *gTmdNormals, *gTmdPrimitives, *gTmdVertices;
extern int gTmdPrimitiveCount;

int OpenTIM(u32 *src) {
    gTimCursor = src;
    return 0;
}

TimImage *ReadTIM(TimImage *img) {
    int size = readTimHeader(gTimCursor, img);
    if (size == -1)
        return 0;
    gTimCursor += size;
    return img;
}

void OpenTMD(u32 *src, int index) {
    gTmdPrimitiveCount = readTmdObject(src, index, &gTmdPrimitives, &gTmdVertices, &gTmdNormals);
}
