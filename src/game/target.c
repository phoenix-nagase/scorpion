#include "types.h"

typedef struct {
    int type, field04, index, parent, child, field14, target;
    int field1C, count;
    u8 pad24[12];
    int active;
    u8 pad34[16];
    int field44;
} TargetObject;

extern TargetObject *gFlightObjects[];

int isTargetSaturated(int target) {
    int i, count = 0;
    TargetObject *obj;

    if (target == 0) {
        for (i = 1; i < 64; i++) {
            obj = gFlightObjects[i];
            if (obj->active && obj->target == target && obj->type != 2) {
                if (++count >= 2) {
                    return 1;
                }
            }
        }
    } else {
        for (i = 1; i < 64; i++) {
            if (i != target) {
                obj = gFlightObjects[i];
                if (obj->active && obj->target == target) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
