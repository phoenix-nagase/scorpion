#include "actor.h"

unsigned gLoaderActiveCount, gLoaderVisibleCount;

void SetPolyFT4(void *);
void SetSemiTrans(void *, int);
void SetShadeTex(void *, int);

LoaderActor *initLoaderActor(LoaderActor *actor, ActorQuad *quad, ActorTexture *texture, u8 count) {
    u16 i;

    actor->count = count;
    actor->tasks[0] = 0;
    actor->tasks[1] = 0;
    actor->tasks[2] = 0;
    actor->tasks[3] = 0;
    actor->slot = 0;
    actor->hidden = 0;
    actor->flags = 0;
    actor->priority = 0;
    actor->depth = 0;
    actor->scale = 4096;
    actor->angle = 4096;
    actor->x = 0;
    actor->y = 0;
    actor->vx = 0;
    actor->vy = 0;
    actor->scaleRate = 0;
    actor->turnRate = 0;
    actor->mx = 0;
    actor->my = 0;
    actor->quads = quad;
    for (i = 0; i < count; quad++, i++, texture++) {
        quad->texture = texture;
        SetPolyFT4(quad->packet);
        SetSemiTrans(quad->packet, 0);
        SetShadeTex(quad->packet, 1);
    }
    return actor;
}

int freeLoaderSlot(void) {
    int i;
    for (i = 0; i < 120; i++) {
        if (!gLoaderActors[i])
            return i;
    }
    return -1;
}

int attachLoaderActor(u16 task, LoaderActor *actor, u16 slot) {
    int id = freeLoaderSlot();
    if (id == -1)
        return 0;
    {
        actor->tasks[slot] = task;
        gLoaderActors[id] = actor;
        actor->slot = id;
        return 1;
    }
}

void removeLoaderActor(LoaderActor *actor) {
    actor->tasks[0] = 0;
    gLoaderActors[actor->slot] = 0;
}

int compareLoaderPriority(LoaderActor *a, LoaderActor *b) {
    return a->priority - b->priority;
}

int compareLoaderDepth(LoaderActor *a, LoaderActor *b) {
    return a->depth - b->depth;
}

void collectLoaderActors(void) {
    int i;
    LoaderActor *actor;

    gLoaderActiveCount = 0;
    for (i = 0; i < 120; i++) {
        actor = gLoaderActors[i];
        if (actor && actor->tasks[0])
            gLoaderActive[gLoaderActiveCount++] = actor;
    }
    sortLoaderEntries(gLoaderActive, 0, gLoaderActiveCount - 1, compareLoaderPriority);
}

void sortVisibleActors(void) {
    sortLoaderEntries(gLoaderVisible, 0, gLoaderVisibleCount - 1, compareLoaderDepth);
}

void drawLoaderActors(void) {
    unsigned i;
    unsigned j;
    LoaderActor *actor;
    ActorQuad *quad;

    for (i = 0; i < gLoaderVisibleCount; i++) {
        actor = gLoaderVisible[i];
        j = actor->slot;
        if (gLoaderActors[j] && !actor->hidden) {
            quad = actor->quads;
            for (j = 0; j < actor->count; j++, quad++)
                AddPrim(gLoaderActiveTables.third, quad->packet);
        }
    }
}

void updateLoaderActors(void) {
    collectLoaderActors();
    runLoaderTasks(0);
    projectLoaderActors();
    sortVisibleActors();
    drawLoaderActors();
}

void swapLoaderEntries(LoaderActor **entries, int left, int right) {
    LoaderActor *tmp = entries[left];
    entries[left] = entries[right];
    entries[right] = tmp;
}

void sortLoaderEntries(LoaderActor **entries, int left, int right, ActorCompare compare) {
    int i, last;
    if (left >= right)
        return;
    swapLoaderEntries(entries, left, (left + right) / 2);
    last = left;
    for (i = left + 1; i <= right; i++) {
        if (compare(entries[i], entries[left]) < 0)
            swapLoaderEntries(entries, ++last, i);
    }
    swapLoaderEntries(entries, left, last);
    sortLoaderEntries(entries, left, last - 1, compare);
    sortLoaderEntries(entries, last + 1, right, compare);
}
