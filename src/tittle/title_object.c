#include "title_object.h"

void initMenuObject(MenuObject *obj, int flags, MenuObject *parent, const int *code) {
    obj->flags = flags;
    obj->mode = 0;
    INIT_TITLE_SCRIPT(obj, parent, code);
    obj->count = 0;
    obj->parts = 0;
}
