#include "actor.h"

unsigned gLoaderActiveCount, gLoaderVisibleCount;

void runLoaderTasks(int slot) {
    unsigned i;
    LoaderActor *actor;

    for (i = 0; i < 120; i++) {
        actor = gLoaderActors[i];
        if (actor)
            gLoaderTasks[actor->tasks[slot]](actor, slot);
    }
}

void idleLoaderTask(LoaderActor *actor, int slot) {}

void resetLoaderActors(void) {
    int i;

    gLoaderActiveCount = 0;
    gLoaderVisibleCount = 0;
    for (i = 0; i < 120; i++) {
        gLoaderActors[i] = 0;
        gLoaderActive[i] = 0;
        gLoaderVisible[i] = 0;
    }
    {
        /* FAKE(asm): materialize the idle address before the reverse loop. */
        register ActorTask idle __asm__("$4") = idleLoaderTask;
        __asm__("" : : "r"(idle));
        for (i = 19; i >= 0; i--)
            gLoaderTasks[i] = idle;
    }
}

s16 addLoaderTask(ActorTask task) {
    unsigned i;

    for (i = 1; i < 20; i++) {
        if (gLoaderTasks[i] == idleLoaderTask) {
            gLoaderTasks[i] = task;
            return i;
        }
    }
    return -1;
}

int removeLoaderTask(u16 slot) {
    if (slot < 20) {
        gLoaderTasks[slot] = idleLoaderTask;
        return 1;
    }
    return -1;
}
