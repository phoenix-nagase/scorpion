#include "types.h"

typedef struct {
    int type, distance, index, parent, child, field14, target;
    int field1C, count, model, frame, field2C, active;
    int field34, field38, field3C, field40;
} ObjectHeader;

void clearObjectHeader(ObjectHeader *obj) {
    obj->field2C = 0;
    obj->frame = 0;
    obj->field40 = 0;
    obj->field1C = 0;
    obj->count = 0;
    obj->field38 = 0;
    obj->field3C = 0;
    obj->field34 = 0;
    obj->active = 0;
    obj->parent = obj->child = obj->field14 = obj->target = -1;
}
