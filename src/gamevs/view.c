#include "flight_object.h"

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
    } else if (gViewMode == 2) {
        int i;
        extern int gViewedObject;

        if (gViewedObject > 64) {
            gViewedObject = 0;
        }
        for (i = gViewedObject + 1; i <= 64; i++) {
            if (gFlightObjects[i]->active && gFlightObjects[i]->type != 2) {
                break;
            }
        }
        gViewedObject = i;
        if (i > 64) {
            gViewMode = 0;
            gTargetView = 0;
        }
    }
}
