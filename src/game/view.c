#include "types.h"

typedef struct { u8 pad[12]; int target; } ViewTarget;

extern int gViewMode;
extern int gTargetView;

void toggleViewTarget(ViewTarget *v) {
    if (gViewMode < 2) {
        gViewMode++;
    }
    if (gViewMode == 1) {
        gTargetView = 1;
        v->target = -1;
    } else {
        gViewMode = 0;
        gTargetView = 0;
    }
}
