#include "sprite.h"

extern int gLoaderFrameCount, gLoaderBusy;
extern ActorTexture gLandingTextures[];
extern LoaderSprite gLandingActor;
extern ActorQuad gLandingQuad;
int gLandingReady;
s16 gLandingTask;

void animateLanding(LoaderSprite *s, int slot) {
    ActorQuad *quad = s->actor.quads;

    switch (s->actor.tasks[2]) {
    case 0:
        HIGH(s->actor.x) = 284;
        HIGH(s->actor.y) = 196;
        s->actor.mx = 12;
        s->actor.my = 12;
        s->index = 0;
        s->actor.tasks[2]++;
        break;
    case 1:
        if (!(gLoaderFrameCount & 3)) {
            if (++s->index > 16)
                s->index = 0;
        }
        quad->texture = &gLandingTextures[s->index];
        if (!gLoaderBusy) {
            s->actor.tasks[2]++;
            quad->texture = &gLandingTextures[17];
            s->index = 0;
        }
        break;
    case 2:
        if (++s->index > 10)
            removeLoaderActor(&s->actor);
        break;
    }
}

void updateLandingScreen(void) {
    int i;

    if (!gLandingReady) {
        gLandingReady = 1;
        for (i = 0; i < 18; i++) {
            gLandingTextures[i].page = GetTPage(0, 1, 0, 256);
            gLandingTextures[i].clut = GetClut(0, 0);
        }
        initLoaderActor(&gLandingActor.actor, &gLandingQuad, gLandingTextures, 1);
        gLandingTask = addLoaderTask((ActorTask)animateLanding);
        ((int (*)(int, LoaderActor *, int))attachLoaderActor)(gLandingTask, &gLandingActor.actor, 0);
    }
}
