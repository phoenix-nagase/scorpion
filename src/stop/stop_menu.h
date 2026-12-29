#ifndef STOP_MENU_H
#define STOP_MENU_H

#include "../tittle/title_sprite.h"

typedef struct StopRow {
    struct StopRow *prev, *next;
    int state, index;
    GpuRect rect;
    TitleSprite sprite;
} StopRow;

typedef struct {
    int width, height;
    const u8 **lines;
    int count;
    StopRow *rows;
} StopList;

extern StopList gStopList;
extern StopRow gStopRows[];
extern MenuObject gStopObjects[], *gStopTextScript;
extern const u8 *gStopLines[];
extern GpuRect gStopClut;
extern short gStopClutFields[], gStopClutY, gStopClutWidth, gStopClutHeight; /* ALIAS: palette rectangle fields */
extern u32 gStopPalette[];
extern void initMenuSprite(TitleSprite *);

#endif
