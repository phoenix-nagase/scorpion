#include "types.h"

typedef struct { int x, y, z; } AimPoint;
typedef struct {
    u8 pad00[0x34];
    int nearby;
    u8 pad38[0x10];
    AimPoint position;
} RangeObject;
extern AimPoint gRangeOrigin;

void clearOutsideRange(RangeObject *obj, int limit) {
    if (__builtin_abs(obj->position.x - gRangeOrigin.x) > limit ||
        __builtin_abs(obj->position.z - gRangeOrigin.z) > limit) {
        obj->nearby = 0;
    }
}
