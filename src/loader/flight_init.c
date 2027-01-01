#include "sprite.h"

typedef struct {
    u8 pad[0x1A8];
    int stage;
    int reserved[5];
    int nextProgram;
} LoaderStage;

extern LoaderStage *gLoaderState;
int gLoaderAdvanced;

extern u32 gLoaderHudTim[], gLoaderSpritesTim[], gLoaderAdvancedTim[];
extern u8 gLoaderFrames[][112];
void loadLoaderImages(u32 **, u16);

void loadFlightImages(void) {
    u32 *images[6];

    gLoaderAdvanced = gLoaderState->stage >= 10;
    images[0] = gLoaderHudTim;
    images[1] = !gLoaderAdvanced ? gLoaderSpritesTim : gLoaderAdvancedTim;
    gLoaderFrames[0][25] = 60;
    gLoaderFrames[0][26] = 120;
    gLoaderFrames[0][27] = 120;
    gLoaderFrames[1][25] = 60;
    gLoaderFrames[1][26] = 120;
    gLoaderFrames[1][27] = 120;
    loadLoaderImages(images, 2);
}

extern u8 gLoaderColor[3];
int biosRandom(void);

void placeLoaderBorder(LoaderSprite *, int);
s16 gFlightBorderTask;
extern ActorTexture gFlightBorderTextures[];
extern LoaderSprite gFlightBorderSprites[];
extern ActorQuad gFlightBorderQuads[];

void spinLoaderSprite(LoaderSprite *, int);
s16 gFlightSpinnerTask;
extern ActorTexture gFlightSpinnerTextures[];
extern LoaderSprite gFlightSpinnerSprites[];
extern ActorQuad gFlightSpinnerQuads[];

void flyLoaderPlayer(LoaderSprite *, int);
s16 gFlightPlayerTask;
extern ActorTexture gFlightPlayerTextures[];
extern LoaderSprite gFlightPlayerSprites[];
extern ActorQuad gFlightPlayerQuads[];

void scrollLoaderSprite(LoaderSprite *, int);
s16 gFlightScrollTask;
extern ActorTexture gFlightScrollTextures[];
extern LoaderSprite gFlightScrollSprites[];
extern ActorQuad gFlightScrollQuads[];

void flyLoaderBonus(LoaderSprite *, int);
s16 gFlightBonusTask;
extern ActorTexture gFlightBonusTextures[];
extern LoaderSprite gFlightBonusSprites[];
extern ActorQuad gFlightBonusQuads[];

void flyLoaderTarget(LoaderSprite *, int);
s16 gFlightTargetTask;
extern ActorTexture gFlightTargetTextures[][9];
extern LoaderSprite gFlightTargetSprites[];
extern ActorQuad gFlightTargetQuads[];

void flyLoaderSprite(LoaderSprite *, int);
s16 gFlightFlierTask;
extern ActorTexture gFlightFlierTextures[][3];
extern LoaderSprite gFlightFlierSprites[];
extern ActorQuad gFlightFlierQuads[];

/* Preserve the signed task index in the call. */
#define attachTask ((int (*)(int, LoaderActor *, int))attachLoaderActor)

void initFlightSprites(void) {
    int i, j;

    gLoaderColor[0] = 10;
    gLoaderColor[1] = 10;
    gLoaderColor[2] = 10;
    gFlightBorderTask = addLoaderTask((ActorTask)placeLoaderBorder);
    for (i = 0; i < 4; i++) {
        gFlightBorderTextures[i].page = GetTPage(0, 1, 0, 0);
        gFlightBorderTextures[i].clut = GetClut(0, 63);
        initLoaderActor(&gFlightBorderSprites[i].actor, &gFlightBorderQuads[i], &gFlightBorderTextures[i], 1);
        attachTask(gFlightBorderTask, &gFlightBorderSprites[i].actor, 0);
        gFlightBorderSprites[i].index = i;
    }
    gFlightScrollTask = addLoaderTask((ActorTask)scrollLoaderSprite);
    gFlightScrollTextures[0].page = GetTPage(0, 1, 64, 0);
    gFlightScrollTextures[1].page = GetTPage(0, 1, 64, 0);
    gFlightScrollTextures[0].clut = GetClut(64, 61);
    gFlightScrollTextures[1].clut = GetClut(64, 61);
    initLoaderActor(&gFlightScrollSprites[0].actor, gFlightScrollQuads, gFlightScrollTextures, 1);
    attachTask(gFlightScrollTask, &gFlightScrollSprites[0].actor, 0);
#ifdef REGION_EUR
    switch (gLoaderState->nextProgram) {
    case 5:
        gFlightScrollSprites[0].index = 0x10B4C;
        break;
    case 2:
        gFlightScrollSprites[0].index = 0xBA00;
        break;
    default:
        gFlightScrollSprites[0].index = 0xD599;
        break;
    }
#else
    switch (gLoaderState->nextProgram) {
    case 5:
        gFlightScrollSprites[0].index = 0xDEC0;
        break;
    case 2:
        gFlightScrollSprites[0].index = 0x9B00;
        break;
    default:
        gFlightScrollSprites[0].index = 0xB200;
        break;
    }
#endif
    gFlightSpinnerTask = addLoaderTask((ActorTask)spinLoaderSprite);
    for (i = 0; i < 8; i++) {
        gFlightSpinnerTextures[i].page = GetTPage(0, 1, 64, 0);
        gFlightSpinnerTextures[i].clut = GetClut(64, 62);
        initLoaderActor(&gFlightSpinnerSprites[i].actor, &gFlightSpinnerQuads[i], &gFlightSpinnerTextures[i], 1);
    }
    gFlightPlayerTask = addLoaderTask((ActorTask)flyLoaderPlayer);
    for (i = 0; i < 4; i++) {
        gFlightPlayerTextures[i].page = GetTPage(0, 1, 64, 0);
        gFlightPlayerTextures[i].clut = GetClut(64, 61);
    }
    initLoaderActor(&gFlightPlayerSprites[0].actor, gFlightPlayerQuads, gFlightPlayerTextures, 1);
    gFlightBonusTask = addLoaderTask((ActorTask)flyLoaderBonus);
    for (i = 0; i < 4; i++) {
        gFlightBonusTextures[i].page = GetTPage(0, 1, 64, 0);
        gFlightBonusTextures[i].clut = !gLoaderAdvanced ? GetClut(64, 62) : GetClut(64, 61);
    }
    initLoaderActor(&gFlightBonusSprites[0].actor, gFlightBonusQuads, gFlightBonusTextures, 1);
    gFlightTargetTask = addLoaderTask((ActorTask)flyLoaderTarget);
    for (i = 0; i < 16; i++) {
        for (j = 0; j < 4; j++) {
            gFlightTargetTextures[i][j].page = GetTPage(0, 1, 64, 0);
            gFlightTargetTextures[i][j].clut = GetClut(64, 62);
        }
        for (j = 4; j < 9; j++) {
            gFlightTargetTextures[i][j].page = GetTPage(0, 1, 64, 0);
            gFlightTargetTextures[i][j].clut = GetClut(64, 63);
        }
        initLoaderActor(&gFlightTargetSprites[i].actor, &gFlightTargetQuads[i], gFlightTargetTextures[i], 1);
    }
    gFlightFlierTask = addLoaderTask((ActorTask)flyLoaderSprite);
    for (i = 0; i < 24; i++) {
        for (j = 0; j < 3; j++) {
            gFlightFlierTextures[i][j].page = GetTPage(0, 1, 64, 0);
            gFlightFlierTextures[i][j].clut = GetClut(64, 61);
        }
        initLoaderActor(&gFlightFlierSprites[i].actor, &gFlightFlierQuads[i], gFlightFlierTextures[i], 1);
        gFlightFlierSprites[i].index = i * 6;
        attachTask(gFlightFlierTask, &gFlightFlierSprites[i].actor, 0);
    }
    attachTask(gFlightBonusTask, &gFlightBonusSprites[0].actor, 0);
    gFlightBonusSprites[0].index = biosRandom() % 420;
    attachTask(gFlightPlayerTask, &gFlightPlayerSprites[0].actor, 0);
    gFlightPlayerSprites[0].index = 0;
    for (i = 0; i < 16; i++) {
        attachTask(gFlightTargetTask, &gFlightTargetSprites[i].actor, 0);
        gFlightTargetSprites[i].index = gLoaderAdvanced;
    }
}
