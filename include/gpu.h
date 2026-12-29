#ifndef GPU_H
#define GPU_H

#include "types.h"

typedef struct {
    s16 x, y, w, h;
} GpuRect;

typedef struct {
    GpuRect clip;
    s16 offsetX, offsetY;
    GpuRect textureWindow;
    u16 page;
    u8 dither, drawToDisplay;
    u8 clear, red, green, blue;
    u32 packet[16];
} GpuDrawEnv;

typedef void (*GpuCommand)(void *, u32 *);
typedef void (*DrawCallback)(void);

typedef struct {
    u32 unknown00;
    int (*submit)(GpuCommand, u32 *, u32);
    int (*enqueue)(GpuCommand, void *, int, u32);
    GpuCommand clear;
    void (*writeControl)(u32);
    int (*send)(u32 *, int);
    GpuCommand draw;
    GpuCommand store;
    GpuCommand load;
    u32 unknown24;
    u32 (*readRegister)(int);
    int (*clearReverse)(u32 *, int);
    u32 unknown30;
    int (*reset)(int);
    u32 (*readStatus)(void);
    int (*sync)(int);
} GpuDriver;

extern GpuDriver *gGpuDriver;
extern int (*gGpuPrintf)(const char *, ...);
extern int gGpuDebug, gGpuType, gGpuQueue;
extern DrawCallback gGpuCallback;

typedef struct {
    GpuRect display, screen;
    u8 interlace, rgb24, pad[2];
} GpuDisplayEnv;

extern GpuDisplayEnv gCurrentDisplayEnv;
u32 encodeTextureWindow(GpuRect *);
u32 encodeAreaStart(s16, s16);
u32 encodeAreaEnd(s16, s16);
u32 encodeOffset(s16, s16);
u32 encodeDrawMode(int, int, u16);

GpuDisplayEnv *PutDispEnv(GpuDisplayEnv *env);
GpuDrawEnv *PutDrawEnv(GpuDrawEnv *env);
int GetGraphType(void);
DrawCallback DrawSyncCallback(DrawCallback callback);
int DrawSync(int mode);
int LoadImage(GpuRect *rect, u32 *pixels);
u16 GetTPage(int depth, int blend, int x, int y);
u16 GetClut(int x, int y);
void SetDispMask(int enabled);
u32 *ClearOTagR(u32 *table, int count);
void DrawOTag(u32 *table);
void AddPrim(u32 *table, void *packet);

#endif
