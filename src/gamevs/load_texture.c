#include "gpu.h"

typedef struct {
    u16 x, y, w, h;
} TextureRect;

typedef struct {
    u32 mode;
    TextureRect pixels;
    u32 *data;
    TextureRect palette;
    u32 *colors;
} Texture;

extern void readTextureInfo(u32 *, Texture *);
extern int LoadImage(GpuRect *, u32 *);
extern int DrawSync(int);

void loadTexture(u32 *src) {
    GpuRect rect;
    Texture texture;
    register u32 *data __asm__("$5"); /* FAKE(asm): preload texture data before the first rectangle store */
    register GpuRect *area __asm__("$4"); /* FAKE(asm): keep the rectangle address across the call setup */
    u16 value;
    readTextureInfo(src + 1, &texture);
    value = texture.pixels.x;
    data = texture.data;
    rect.x = value;
    rect.y = texture.pixels.y;
    rect.w = texture.pixels.w;
    value = texture.pixels.h;
    area = &rect;
    __asm__("" : "=r"(area) : "0"(area)); /* FAKE(asm): force the rectangle address before the final store */
    rect.h = value;
    LoadImage(area, data);
    DrawSync(0);
    if ((texture.mode >> 3) & 1) {
        value = texture.palette.x;
        data = texture.colors;
        rect.x = value;
        rect.y = texture.palette.y;
        rect.w = texture.palette.w;
        value = texture.palette.h;
        area = &rect;
        __asm__("" : "=r"(area) : "0"(area)); /* FAKE(asm): force the rectangle address before the final store */
        __asm__("nop"); /* FAKE(asm): preserve the original palette load delay */
        rect.h = value;
        LoadImage(area, data);
        DrawSync(0);
    }
}

void loadTextureAt(u32 *src, int x, int y, int cx, int cy) {
    GpuRect rect;
    Texture texture;
    register u32 *data __asm__("$5"); /* FAKE(asm): preload texture data before the first rectangle store */
    register GpuRect *area __asm__("$4"); /* FAKE(asm): keep the rectangle address across the call setup */
    u16 value;
    readTextureInfo(src + 1, &texture);
    if (x < 0) {
        rect.x = texture.pixels.x;
        rect.y = texture.pixels.y;
    } else {
        rect.x = x;
        rect.y = y;
    }
    value = texture.pixels.w;
    data = texture.data;
    rect.w = value;
    value = texture.pixels.h;
    area = &rect;
    __asm__("" : "=r"(area) : "0"(area)); /* FAKE(asm): force the rectangle address before the final store */
    rect.h = value;
    LoadImage(area, data);
    if ((texture.mode >> 3) & 1) {
        if (cx < 0) {
            rect.x = texture.palette.x;
            rect.y = texture.palette.y;
        } else {
            rect.x = cx;
            rect.y = cy;
        }
        value = texture.palette.w;
        data = texture.colors;
        rect.w = value;
        value = texture.palette.h;
        area = &rect;
        __asm__("" : "=r"(area) : "0"(area)); /* FAKE(asm): force the rectangle address before the final store */
        rect.h = value;
        LoadImage(area, data);
    }
}
