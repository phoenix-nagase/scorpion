#include "types.h"

typedef struct {
    s16 pad[10], page; u8 flags[2], clear, red, green, blue;
    u8 rest[64];
    struct { s16 x, y, w, h, screenX, screenY, screenW, screenH; u8 interlaced, rgb24, pad[2]; } display;
} Buffer;

extern Buffer gBuffers[], *gActiveBuffer;
extern int gBufferIndex;
extern u8 gBackdrop[];
extern int gFrameCount;
extern u32 *gOrderingTables[][2], *gOrderingCursor, **gTableHeads[];
extern int gFinished;

void PutDispEnv(void *);
void PutDrawEnv(void *);
void ClearOTagR(u32 *, int);
void DrawOTag(u32 *);
void initScreen(void);
void swapBuffers(void);
void updateScreen(void);
void DrawSync(int);
void VSync(int);
void present(void);
void draw(void);
void StopCallback(void);
void ResetGraph(int);
void launch(void);

typedef struct { s16 x, y, w, h; } Rect;
typedef struct {
    int mode;
    Rect *palette;
    u32 *colors;
    Rect *pixels;
    u32 *image;
} Tim;
typedef struct { u32 tag; u8 red, green, blue, code; s16 x, y, w, h; } Tile;
typedef struct { u32 words[3]; } DrawMode;

int OpenTIM(u32 *);
int ReadTIM(Tim *);
void LoadImage(Rect *, u32 *);
extern char gTimOpenError[], gTimReadError[];
void biosPrintf(char *);
void SetDefDrawEnv(Buffer *, int, int, int, int);
void SetDefDispEnv(void *, int, int, int, int);
void SetDispMask(int);
void AddPrim(u32 *, void *);
extern Tile gTiles[];
extern DrawMode gDrawModes[];
extern int gDelay;
