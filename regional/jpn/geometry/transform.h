#include "types.h"

typedef struct {
    s16 m[3][3];
    int t[3];
} GsAxisMatrix;

typedef struct GsCoord {
    int flags;
    GsAxisMatrix local, world;
    void *params;
    struct GsCoord *parent, *child;
} GsCoord;

extern GsCoord *gGsCoordPath[];
extern GsAxisMatrix gGsViewMatrix;
void gsComposeLeft(GsAxisMatrix *, GsAxisMatrix *);
void gsComposeRight(GsAxisMatrix *, GsAxisMatrix *);

#ifdef SCREEN
#define TRANSFORM gsGetScreenTransform
#else
#define TRANSFORM gsGetWorldTransform
#endif

void TRANSFORM(GsCoord *coord, GsAxisMatrix *out) {
    int depth = 0;
    int dirty = 100;

    gGsCoordPath[0] = coord;
    while (coord->parent) {
        if (!coord->flags)
            dirty = depth;
        coord = coord->parent;
        gGsCoordPath[++depth] = coord;
    }
    if (depth == 0) {
        *out = gGsCoordPath[0]->local;
    } else if (dirty == 100) {
        *out = gGsCoordPath[0]->world;
        __asm__ volatile("" : : "r"(depth) : "memory"); /* FAKE(asm): keep the matrix copy before the depth change */
        depth = 0;
    } else if (dirty + 1 == depth) {
        *out = gGsCoordPath[dirty + 1]->local;
        __asm__ volatile("" : "=r"(dirty) : "0"(dirty) : "memory"); /* FAKE(asm): keep the matrix copy before the depth change */
        depth = dirty + 1;
    } else {
        *out = gGsCoordPath[dirty + 1]->world;
        __asm__ volatile("" : "=r"(dirty) : "0"(dirty) : "memory"); /* FAKE(asm): keep the matrix copy before the depth change */
        depth = dirty + 1;
    }
    while (depth > 0) {
        gsComposeLeft(out, &gGsCoordPath[depth - 1]->local);
        gGsCoordPath[depth - 1]->world = *out;
        gGsCoordPath[depth - 1]->flags = 1;
        depth--;
    }
#ifdef SCREEN
    gsComposeRight(&gGsViewMatrix, out);
#endif
}
