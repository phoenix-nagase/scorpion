#ifndef LOADER_ACTOR_H
#define LOADER_ACTOR_H

#include "gpu.h"
#include "loader.h"

typedef struct {
    s16 x, y;
    u16 page, clut;
    u8 u, v, w, h;
} ActorTexture;

typedef struct {
    ActorTexture *texture;
    u32 packet[10];
} ActorQuad;

typedef struct {
    u16 tasks[4], slot;
    u8 hidden, count, flags, pad[3];
    s16 priority, depth, scale, angle, mx, my;
    int vx, vy, scaleRate, turnRate, x, y;
    ActorQuad *quads;
} LoaderActor;

typedef void (*ActorTask)(LoaderActor *, int);
typedef int (*ActorCompare)(LoaderActor *, LoaderActor *);
extern LoaderActor *gLoaderActors[], *gLoaderVisible[], *gLoaderActive[];
extern ActorTask gLoaderTasks[];
extern unsigned gLoaderActiveCount, gLoaderVisibleCount;

void runLoaderTasks(int);
void idleLoaderTask(LoaderActor *, int);
void projectLoaderActors(void);
void collectLoaderActors(void);
void sortVisibleActors(void);
void drawLoaderActors(void);
void swapLoaderEntries(LoaderActor **, int, int);
void sortLoaderEntries(LoaderActor **, int, int, ActorCompare);
int compareLoaderPriority(LoaderActor *, LoaderActor *);
int compareLoaderDepth(LoaderActor *, LoaderActor *);
int freeLoaderSlot(void);
s16 addLoaderTask(ActorTask);
LoaderActor *initLoaderActor(LoaderActor *, ActorQuad *, ActorTexture *, u8);
int attachLoaderActor(u16, LoaderActor *, u16);
void removeLoaderActor(LoaderActor *);

#endif
