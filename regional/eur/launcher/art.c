#include "fade.h"

void SetTile(void *);
void SetSemiTrans(void *, int);
void SetSprt(Sprite *);
u16 GetTPage(int, int, int, int);
u16 GetClut(int, int);
void SetDrawMode(void *, int, int, u16, void *);
void loadTimAt(u32 *, s16, s16, s16, s16);
u8 *unpack(u8 *, u8 *);
extern u8 gArt[];

#define SIZE(p, width) (p)->u = 0; (p)->v = 0; (p)->w = width; (p)->h = 240
#define POSITION(p, left) (p)->x = left; (p)->y = 0
#define WHITE(p) (p)->red = 128; (p)->green = 128; (p)->blue = 128

void setupArtwork(void) {
    int i;
    for (i = 0; i < 2; i++) {
        Tile *tile = &gTiles[i];
        SetTile(&gTiles[i]);
        SetSemiTrans(&gTiles[i], 1);
        gTiles[i].red = 16;
        gTiles[i].green = 16;
        gTiles[i].blue = 16;
        tile->x = 0;
        tile->y = 0;
        tile->w = 640;
        tile->h = 480;
        SetDrawMode(&gDrawModes[i], 1, 0, GetTPage(0, 2, 640, 0), 0);
        SetSprt(&gSprites[0][i]);
        SetSprt(&gSprites[1][i]);
        SetSprt(&gSprites[2][i]);
        SetDrawMode(&gPages[0][i], 1, 0, GetTPage(1, 0, 640, 0), 0);
        SetDrawMode(&gPages[1][i], 1, 0, GetTPage(1, 0, 768, 0), 0);
        SetDrawMode(&gPages[2][i], 1, 0, GetTPage(1, 0, 896, 0), 0);
        SIZE(&gSprites[0][i], 256);
        SIZE(&gSprites[1][i], 256);
        SIZE(&gSprites[2][i], 128);
        POSITION(&gSprites[0][i], 0);
        POSITION(&gSprites[1][i], 256);
        POSITION(&gSprites[2][i], 512);
        WHITE(&gSprites[0][i]);
        WHITE(&gSprites[1][i]);
        WHITE(&gSprites[2][i]);
        gSprites[0][i].clut = GetClut(0, 480);
        gSprites[1][i].clut = GetClut(0, 480);
        gSprites[2][i].clut = GetClut(0, 480);
    }
    unpack(gArt, (u8 *)0x80100000);
    loadTimAt((u32 *)0x80100000, 640, 0, 0, 480);
}
