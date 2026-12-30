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

void gsGetWorldAndScreenMatrices(GsCoord *coord, GsAxisMatrix *out, GsAxisMatrix *screen) {
    int depth = 0;
    int dirty = 100;

    for (;;) {
        gGsCoordPath[depth] = coord;
        if (!coord->parent) {
            if (!coord->flags)
                dirty = depth;
            break;
        }
        if (!coord->flags)
            dirty = depth;
        coord = coord->parent;
        depth++;
    }
    if (depth == 0) {
        *out = gGsCoordPath[0]->local;
    } else if (dirty == 100) {
        depth = 0;
        *out = gGsCoordPath[0]->world;
    } else if (dirty == depth) {
        *out = gGsCoordPath[depth]->local;
    } else {
        *out = gGsCoordPath[dirty + 1]->world;
        depth = dirty + 1;
    }
    while (depth > 0) {
        gsComposeLeft(out, &gGsCoordPath[depth - 1]->local);
        gGsCoordPath[depth - 1]->world = *out;
        gGsCoordPath[depth - 1]->flags = 1;
        depth--;
    }
    *screen = *out;
    gsComposeRight(&gGsViewMatrix, screen);
}
