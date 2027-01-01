#include "gpu.h"

typedef struct {
    u32 tag;
    u8 r, g, b, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 page;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad2;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad3;
} LoaderPanel;

typedef struct {
    GpuDrawEnv draw;
    GpuDisplayEnv display;
} LoaderFrame;

typedef struct {
    u8 pad[0x148];
    int flags;
} LoaderPanelState;

extern u32 *gLoaderActiveTables; /* ALIAS: first active ordering table. */
extern LoaderPanelState *gLoaderState;
extern LoaderPanel gLandingPanels[];
extern LoaderFrame gLoaderFrames[];
extern u32 gLoaderLandingImages[], gLoaderHudTim[], gLoaderCodeTim[];
extern u8 gLoaderColor[];
extern u16 gLoaderHeld[];
u32 **gLandingImages;
int gLoaderScreen;

unsigned relocateLoaderFiles(unsigned *);
void readLoaderPad(void);
int VSync(int);
void SetDefDrawEnv(GpuDrawEnv *, int, int, int, int);
void SetDefDispEnv(GpuDisplayEnv *, int, int, int, int);
void SetPolyFT4(void *);
void placeLoaderImage(u32 **, int, int, int, u16);
void loadLoaderImages(u32 **, u16);
void loadFlightImages(void);

void chooseLoaderScreen(void) {
    u32 *images[2];

    gLandingImages = (u32 **)gLoaderLandingImages;
    relocateLoaderFiles((unsigned *)gLandingImages);
    gLandingImages++;
    readLoaderPad();
    VSync(0);
    readLoaderPad();
    VSync(0);
    readLoaderPad();
    VSync(0);
    if ((gLoaderHeld[0] & 0x28) == 0x28)
        gLoaderScreen = 1;
    else if (gLoaderState->flags < 0)
        gLoaderScreen = 2;
    else
        gLoaderScreen = 0;
    switch (gLoaderScreen) {
    case 0:
        SetDefDrawEnv(&gLoaderFrames[0].draw, 0, 1, 320, 240);
        SetDefDrawEnv(&gLoaderFrames[1].draw, 0, 240, 320, 240);
        SetDefDispEnv(&gLoaderFrames[1].display, 0, 1, 320, 240);
        SetDefDispEnv(&gLoaderFrames[0].display, 0, 1, 320, 240);
        gLoaderFrames[0].draw.clear = 1;
        gLoaderFrames[1].draw.clear = 1;
        PutDispEnv(&gLoaderFrames[0].display);
        PutDrawEnv(&gLoaderFrames[0].draw);
        gLoaderFrames[0].draw.clear = 0;
        gLoaderFrames[1].draw.clear = 0;
#ifdef REGION_EUR
        gLoaderFrames[0].display.screen.x = 0;
        gLoaderFrames[0].display.screen.y = 28;
        gLoaderFrames[1].display.screen.x = 0;
        gLoaderFrames[1].display.screen.y = 28;
#else
        gLoaderFrames[0].display.screen.x = -1;
        gLoaderFrames[0].display.screen.y = 0;
        gLoaderFrames[1].display.screen.x = -1;
        gLoaderFrames[1].display.screen.y = 0;
#endif
        placeLoaderImage(gLandingImages, 0, 256, 0, 0);
        PutDispEnv(&gLoaderFrames[0].display);
        PutDrawEnv(&gLoaderFrames[0].draw);
        SetPolyFT4(&gLandingPanels[0]);
        gLandingPanels[0].x1 = gLandingPanels[0].x3 = 255;
        gLandingPanels[0].y2 = gLandingPanels[0].y3 = 239;
        gLandingPanels[0].u1 = gLandingPanels[0].u3 = 255;
        gLandingPanels[0].v2 = gLandingPanels[0].v3 = 239;
        gLandingPanels[0].page = 16;
        gLandingPanels[0].clut = 0;
        gLandingPanels[0].r = 128;
        gLandingPanels[0].g = 128;
        gLandingPanels[0].b = 128;
        SetPolyFT4(&gLandingPanels[1]);
        gLandingPanels[1].x0 = gLandingPanels[1].x2 = 256;
        gLandingPanels[1].x1 = gLandingPanels[1].x3 = 319;
        gLandingPanels[1].y0 = gLandingPanels[1].y1 = 0;
        gLandingPanels[1].y2 = gLandingPanels[1].y3 = 239;
        gLandingPanels[1].u1 = gLandingPanels[1].u3 = 63;
        gLandingPanels[1].v2 = gLandingPanels[1].v3 = 239;
        gLandingPanels[1].page = 17;
        gLandingPanels[1].clut = 0;
        gLandingPanels[1].r = 128;
        gLandingPanels[1].g = 128;
        gLandingPanels[1].b = 128;
        SetPolyFT4(&gLandingPanels[2]);
        gLandingPanels[2].x0 = gLandingPanels[2].x2 = 255;
        gLandingPanels[2].x1 = gLandingPanels[2].x3 = 257;
        gLandingPanels[2].y2 = gLandingPanels[2].y3 = 239;
        gLandingPanels[2].u0 = gLandingPanels[2].u2 = 255;
        gLandingPanels[2].u1 = gLandingPanels[2].u3 = 255;
        gLandingPanels[2].v2 = gLandingPanels[2].v3 = 239;
        gLandingPanels[2].page = 16;
        gLandingPanels[2].clut = 0;
        gLandingPanels[2].r = 128;
        gLandingPanels[2].g = 128;
        gLandingPanels[2].b = 128;
        ClearOTagR(gLoaderActiveTables, 2);
        AddPrim(gLoaderActiveTables, &gLandingPanels[1]);
        AddPrim(gLoaderActiveTables, &gLandingPanels[2]);
        AddPrim(gLoaderActiveTables, &gLandingPanels[0]);
        DrawOTag(gLoaderActiveTables + 1);
        DrawSync(0);
        placeLoaderImage(gLandingImages + 1, 0, 256, 0, 0);
        DrawSync(0);
        break;
    case 1:
        images[0] = gLoaderHudTim;
        images[1] = gLoaderCodeTim;
        loadLoaderImages(images, 2);
        gLoaderColor[0] = 0;
        gLoaderColor[1] = 0;
        gLoaderColor[2] = 0;
        break;
    case 2:
        loadFlightImages();
        break;
    }
}
