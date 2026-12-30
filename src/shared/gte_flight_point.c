#include "gte_io.h"

int projectFlightPoint(void *point, int *screen) {
    int depth;
    GTE_VERTEX(point);
    GTE_RUN("rtps");
    GTE_STORE(14,screen,0);
    GTE_STORE(14,screen,0);
    GTE_READ(19,depth);
    return depth;
}
