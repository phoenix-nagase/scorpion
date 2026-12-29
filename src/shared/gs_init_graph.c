#include "gs_display.h"

u16 gGsBufferIndex, gGsUseDrawOffset;
void gsSetGeometryScreen(int);
void gsSetupEnvironments(u16, u16, u16, u16, u16);
void gsInitDimensions(u16, u16);
void gsResetGraphics(void);
void gsUpdateDrawEnv(void);
void gsUpdateDrawOffset(void);
void ResetGraph(int);
void PutDrawEnv(void *);
void PutDispEnv(void *);

void GsSetProjection(int distance) {
    gsSetGeometryScreen(distance);
}

void gsInitGraph(u16 w, u16 h, u16 mode, u16 dither, u16 rgb) {
    gsSetupEnvironments(w, h, mode, dither, rgb);
    gsResetGraphics();
    gGsBufferIndex = 0;
    gsInitDimensions(w, h);
    gsUpdateDrawEnv();
    gsUpdateDrawOffset();
}

void gsSetupEnvironments(u16 w, u16 h, u16 mode, u16 dither, u16 rgb) {
    ResetGraph(0);
    gGsDrawEnv.offset[0] = gGsDrawEnv.offset[1] = 0;
    gGsDrawEnv.window[0] = gGsDrawEnv.window[1] = gGsDrawEnv.window[2] = gGsDrawEnv.window[3] = 0;
    gGsDrawEnv.page = 0;
    gGsDrawEnv.dither = dither;
    gGsDrawEnv.display = 0;
    gGsDrawEnv.background = 0;
    PutDrawEnv(&gGsDrawEnv);
    gGsDisplayEnv.x = 0;
    gGsDisplayEnv.y = 0;
    gGsDisplayEnv.w = w;
    gGsDisplayEnv.h = h;
    gGsDisplayEnv.screen[0] = 0;
    gGsDisplayEnv.screen[1] = 0;
    gGsDisplayEnv.screen[2] = 0;
    gGsDisplayEnv.screen[3] = 0;
    gGsDisplayEnv.interlace = mode & 1;
    gGsUseDrawOffset = mode & 4;
    gGsDisplayEnv.rgb24 = rgb;
    PutDispEnv(&gGsDisplayEnv);
}

void gsChangeGraph(u16 w, u16 h, u16 mode, u16 dither, u16 rgb) {
    gGsDisplayEnv.w = w;
    gGsDisplayEnv.h = h;
    gGsDrawEnv.page = 0;
    gGsDrawEnv.dither = dither;
    gGsDrawEnv.display = 0;
    gGsDrawEnv.background = 0;
    gGsDisplayEnv.interlace = mode & 1;
    gGsUseDrawOffset = mode & 4;
    gGsDisplayEnv.rgb24 = rgb;
    gsInitDimensions(w, h);
}

typedef struct {
    s16 m[3][3];
    int t[3];
} GsAxisMatrix;


extern GsAxisMatrix gGsIdentityMatrix, gGsInitialView, gGsLightTransform, gGsColorTransform;
extern unsigned gGsScreenWidth, gGsScreenHeight;
extern u8 gGsClearPackets[];
s16 gGsClipBaseX, gGsClipBaseY, gGsCenter;
extern s16 gGsClipX1, gGsClipY1, gGsCenterY;
s16 gGsClipX;
extern s16 gGsClipY, gGsClipWidth, gGsClipHeight;
void SetBlockFill(void *);

void gsInitDimensions(u16 w, u16 h) {
    gGsScreenWidth = w;
    gGsScreenHeight = h;
    gGsIdentityMatrix.m[0][1] = gGsIdentityMatrix.m[0][2] = 0;
    gGsIdentityMatrix.m[1][0] = gGsIdentityMatrix.m[1][2] = 0;
    gGsIdentityMatrix.m[2][0] = gGsIdentityMatrix.m[2][1] = 0;
    gGsIdentityMatrix.t[0] = gGsIdentityMatrix.t[1] = gGsIdentityMatrix.t[2] = 0;
    gGsIdentityMatrix.m[0][0] = 4096;
    gGsIdentityMatrix.m[1][1] = 4096;
    gGsIdentityMatrix.m[2][2] = 4096;
    gGsInitialView = gGsIdentityMatrix;
    gGsLightTransform = gGsIdentityMatrix;
    gGsLightTransform.m[0][0] = gGsLightTransform.m[1][1] = gGsLightTransform.m[2][2] = 0;
    gGsColorTransform = gGsLightTransform;
    gGsInitialView.m[1][1] = (gGsScreenHeight << 14) / gGsScreenWidth / 3;
    gGsClipBaseX = 0;
    gGsClipX1 = 0;
    gGsClipBaseY = 0;
    gGsClipY1 = 0;
    gGsCenter = gGsCenterY = 0;
    gGsClipX = gGsClipY = 0;
    gGsClipWidth = gGsScreenWidth;
    gGsClipHeight = gGsScreenHeight;
    SetBlockFill(gGsClearPackets);
    SetBlockFill(gGsClearPackets + 16);
}
