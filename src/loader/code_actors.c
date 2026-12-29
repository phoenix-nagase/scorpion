#include "sprite.h"

typedef struct {
    u8 pad[0x148];
    int flags;
} CodeState;

extern CodeState *gLoaderState;
extern int gLoaderFrameCount, gLoaderBusy, gLoaderFilesRead;
extern ActorTexture gCodeLetterTextures[], gCodeFlashTextures[];
int gLoaderCodeValue;
int biosRandom(void);

void moveCodeLetter(LoaderSprite *s, int slot) {
    ActorQuad *quad = s->actor.quads;
    int speed, value;

    if (s->index == gLoaderFilesRead) {
        s->actor.tasks[2 + slot] = 2;
        s->actor.scaleRate = -0x18000;
    }
    switch (s->actor.tasks[2 + slot]) {
    case 0:
        s->actor.tasks[2 + slot]++;
        HIGH(s->actor.x) = 160;
        HIGH(s->actor.y) = 88;
        s->actor.mx = 16;
        s->actor.my = 16;
        s->actor.turnRate = 0x400;
        speed = biosRandom() % 2 + 1;
        if (biosRandom() & 1)
            value = -(speed << 1);
        else
            value = speed << 1;
        HIGH(s->actor.vx) = value;
        speed = biosRandom() % 2 + 1;
        if (biosRandom() & 1)
            value = -(speed << 1);
        else
            value = speed << 1;
        HIGH(s->actor.vy) = value;
        break;
    case 1:
        if (gLoaderFrameCount & 1)
            quad->texture = &gCodeLetterTextures[s->index];
        else
            quad->texture = &gCodeFlashTextures[s->index];
        if (HIGH(s->actor.x) + HIGH(s->actor.vx) + s->actor.quads->texture->x < 0)
            s->actor.vx = -s->actor.vx;
        if (HIGH(s->actor.y) + HIGH(s->actor.vy) + s->actor.quads->texture->y < 0)
            s->actor.vy = -s->actor.vy;
        if (HIGH(s->actor.x) + HIGH(s->actor.vx) + s->actor.quads->texture->x >= 320 - s->actor.quads->texture->w)
            s->actor.vx = -s->actor.vx;
        if (HIGH(s->actor.y) + HIGH(s->actor.vy) + s->actor.quads->texture->y >= 176 - s->actor.quads->texture->h)
            s->actor.vy = -s->actor.vy;
        if (!gLoaderBusy) {
            s->actor.tasks[2 + slot]++;
            s->actor.scaleRate = -0x18000;
        }
        break;
    case 2:
        if (s->actor.scale < 0)
            removeLoaderActor(&s->actor);
        break;
    }
}

void moveCodePanel(LoaderSprite *s, int slot) {
    switch (s->actor.tasks[2 + slot]) {
    case 0:
        s->actor.tasks[2 + slot]++;
        HIGH(s->actor.x) = 64;
        HIGH(s->actor.y) = 56;
        s->actor.mx = s->actor.quads->texture->x + 8;
        s->actor.my = s->actor.quads->texture->y + 8;
        break;
    case 1:
        if (HIGH(s->actor.x) + s->actor.quads->texture->x < 0)
            s->actor.vx = -s->actor.vx;
        if (HIGH(s->actor.y) + s->actor.quads->texture->y < 0)
            s->actor.vy = -s->actor.vy;
        if (HIGH(s->actor.x) + s->actor.quads->texture->x >= 320 - s->actor.quads->texture->w)
            s->actor.vx = -s->actor.vx;
        if (HIGH(s->actor.y) + s->actor.quads->texture->y >= 176 - s->actor.quads->texture->h)
            s->actor.vy = -s->actor.vy;
        if (!gLoaderBusy) {
            s->actor.tasks[2 + slot]++;
            s->actor.scaleRate = -0x18000;
        }
        break;
    case 2:
        if (s->actor.scale < 0)
            removeLoaderActor(&s->actor);
        break;
    }
}

void revealCodeBadge(LoaderSprite *s, int slot) {
    switch (s->actor.tasks[2 + slot]) {
    case 0:
        s->actor.hidden = 1;
        HIGH(s->actor.x) = gLoaderCodeValue * 24 + 16;
        HIGH(s->actor.y) = 168;
        switch (s->index) {
        case 0:
            if (gLoaderState->flags & 0x10000) {
                s->actor.tasks[2 + slot]++;
                gLoaderCodeValue++;
            }
            break;
        case 1:
            if (gLoaderState->flags & 0x80000000) {
                s->actor.tasks[2 + slot]++;
                gLoaderCodeValue++;
            }
            break;
        case 2:
            if (gLoaderState->flags & 0x200000) {
                s->actor.tasks[2 + slot]++;
                gLoaderCodeValue++;
            }
            break;
        case 3:
            if (gLoaderState->flags & 0x400000) {
                s->actor.tasks[2 + slot]++;
                gLoaderCodeValue++;
            }
            break;
        case 4:
            if (gLoaderState->flags & 0x1) {
                s->actor.tasks[2 + slot]++;
                gLoaderCodeValue++;
            }
            break;
        }
        break;
    case 1:
        s->actor.hidden = 0;
        s->actor.tasks[2 + slot]++;
        s->actor.mx = s->actor.quads->texture->w >> 1;
        s->actor.my = s->actor.quads->texture->h >> 1;
        s->actor.scale = 0;
        s->actor.angle = 0;
        HIGH(s->actor.scaleRate) = 1;
        HIGH(s->actor.turnRate) = 4;
        break;
    case 2:
        if (s->actor.scale >= 4096) {
            s->actor.turnRate = 0;
            s->actor.scaleRate = 0;
            s->actor.scale = 4096;
        }
        if (!gLoaderBusy) {
            s->actor.tasks[2 + slot]++;
            s->actor.scaleRate = -0x18000;
        }
        break;
    case 3:
        if (s->actor.scale < 0)
            removeLoaderActor(&s->actor);
        break;
    }
}

extern ActorTexture gCodePanelTextures[], gCodeBadgeTextures[];
extern LoaderSprite gCodePanels[], gCodeLetters[], gCodeBadges[];
extern ActorQuad gCodePanelQuads[], gCodeLetterQuads[], gCodeBadgeQuads[];
extern int gCodeLetterCount;
s16 gCodePanelTask, gCodeBadgeTask, gCodeLetterTask;

#define attachTask ((int (*)(int, LoaderActor *, int))attachLoaderActor)

void initCodeActors(void) {
    int i;
    int pad; /* FAKE(pad): original local storage. */

    gCodePanelTask = addLoaderTask((ActorTask)moveCodePanel);
    for (i = 0; i < 10; i++) {
        gCodePanelTextures[i].page = GetTPage(0, 1, 64, 0);
        gCodePanelTextures[i].clut = GetClut(64, 58);
    }
    for (i = 0; i < 10; i++) {
        initLoaderActor(&gCodePanels[i].actor, &gCodePanelQuads[i], &gCodePanelTextures[i], 1);
        gCodePanels[i].index = i;
    }
    for (i = 0; i < 10; i++)
        attachTask(gCodePanelTask, &gCodePanels[i].actor, 0);

    gCodeLetterTask = addLoaderTask((ActorTask)moveCodeLetter);
    for (i = 0; i < 14; i++) {
        gCodeLetterTextures[i].page = GetTPage(0, 1, 64, 0);
        gCodeLetterTextures[i].clut = GetClut(64, 58);
        gCodeFlashTextures[i].page = GetTPage(0, 1, 64, 0);
        gCodeFlashTextures[i].clut = GetClut(64, 58);
    }
    for (i = 0; i < 14; i++) {
        initLoaderActor(&gCodeLetters[i].actor, &gCodeLetterQuads[i], &gCodeLetterTextures[i], 1);
        gCodeLetters[i].index = i;
    }
    for (i = 0; i < gCodeLetterCount + 2; i++) {
        attachTask(gCodeLetterTask, &gCodeLetters[i].actor, 0);
        gCodeLetters[i].index = i;
    }
    gCodeBadgeTask = addLoaderTask((ActorTask)revealCodeBadge);
    for (i = 0; i < 5; i++)
        gCodeBadgeTextures[i].page = GetTPage(0, 1, 64, 0);
    gCodeBadgeTextures[0].clut = GetClut(64, 59);
    gCodeBadgeTextures[1].clut = GetClut(64, 60);
    gCodeBadgeTextures[2].clut = GetClut(64, 63);
    gCodeBadgeTextures[3].clut = GetClut(64, 61);
    gCodeBadgeTextures[4].clut = GetClut(64, 62);
    for (i = 0; i < 5; i++) {
        initLoaderActor(&gCodeBadges[i].actor, &gCodeBadgeQuads[i], &gCodeBadgeTextures[i], 1);
        attachTask(gCodeBadgeTask, &gCodeBadges[i].actor, 0);
        gCodeBadges[i].index = i;
    }
}
