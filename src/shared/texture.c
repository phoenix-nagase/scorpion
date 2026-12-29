#include "types.h"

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

void readTextureInfo(u32 *src, Texture *image) {
    u32 *pixels;

    image->mode = *src;
    if ((image->mode >> 3) & 1) {
        src++;
        pixels = src + (*src >> 2);
        src++;
        image->palette.x = ((u16 *)src)[0];
        image->palette.y = ((u16 *)src)[1];
        src++;
        image->palette.w = ((u16 *)src)[0];
        image->palette.h = ((u16 *)src)[1];
        image->colors = ++src;
        pixels++;
        image->pixels.x = ((u16 *)pixels)[0];
        image->pixels.y = ((u16 *)pixels)[1];
        pixels++;
        image->pixels.w = ((u16 *)pixels)[0];
        image->pixels.h = ((u16 *)pixels)[1];
        image->data = ++pixels;
    } else {
        src += 2;
        image->pixels.x = ((u16 *)src)[0];
        image->pixels.y = ((u16 *)src)[1];
        src++;
        image->pixels.w = ((u16 *)src)[0];
        image->pixels.h = ((u16 *)src)[1];
        image->data = ++src;
    }
}
