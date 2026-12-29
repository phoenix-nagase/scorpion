#include <assert.h>
#include <stdio.h>

#include "../src/shared/model_read.c"
#include "../src/shared/model_open.c"

u32 *gTimCursor;
void *gTmdNormals, *gTmdPrimitives, *gTmdVertices;
int gTmdPrimitiveCount;
char gTimIdFormat[1], gTimModeFormat[1], gTimDataFormat[1], gTmdMessage[1];
char gTmdHeaderFormat[1], gTmdVertexFormat[1], gTmdNormalFormat[1], gTmdPrimitiveFormat[1];

int GetGraphDebug(void) {
    return 0;
}

int bootPrintf(const char *format, ...) {
    (void)format;
    assert(0);
    return 0;
}

static void test_texture_cursor(void) {
    /* Two synthetic headers and an invalid marker, with dummy payloads. */
    u32 words[] = {
        16, 8, 16, 0, 0, 0, 16, 0, 0, 0,
        16, 2, 16, 0, 0, 0,
        0
    };
    TimImage img;

    OpenTIM(words);
    assert(ReadTIM(&img) == &img);
    assert(img.mode == 8 && img.colors == words + 5 && img.pixels == words + 9);
    assert(gTimCursor == words + 10);
    assert(ReadTIM(&img) == &img);
    assert(img.mode == 2 && !img.colors && !img.palette && img.pixels == words + 15);
    assert(!ReadTIM(&img) && gTimCursor == words + 16);
}

static void test_model_offsets(void) {
    struct {
        u32 header[3];
        TmdObject objects[2];
        u8 data[32];
    } model = {0};
    u32 base = sizeof(model.objects);
    model.header[2] = 2;
    model.objects[1].vertices = base;
    model.objects[1].normals = base + 8;
    model.objects[1].primitives = base + 16;
    model.objects[1].primitiveCount = 3;
    OpenTMD(model.header, 1);
    assert(gTmdVertices == model.data && gTmdNormals == model.data + 8);
    assert(gTmdPrimitives == model.data + 16 && gTmdPrimitiveCount == 3);
}

int main(void) {
    test_texture_cursor();
    test_model_offsets();
    puts("Resource tests passed");
    return 0;
}
