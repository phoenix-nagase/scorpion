#include "types.h"

extern void initFlightResources(int); /* PROTO: caller passes an ignored slot */

void loadFlightResources(void) {
    initFlightResources(0);
}
