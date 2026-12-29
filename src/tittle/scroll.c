#include "rows.h"

int scrollTitleRows(MenuObject *obj, int limit, int step) {
    MenuList *list;
    MenuRow *row;
    int index, slot;
    MenuRow *prev;
    register int base __asm__("$2"); /* FAKE(asm): retain previous row number in v0 */
    obj->offsetY += step;
    if ((obj->offsetY / 256) % 16 == 0) {
        list = obj->parts;
        slot = obj->offsetY / -4096 % 17;
        if (slot < 0) slot += list->count;
        row = &list->rows[slot];
        base = obj->offsetY + 255;
        __asm__("" : : "r"(base)); /* FAKE(asm): keep the unused rounding calculation */
        index = row->next->index - 1;
        if (row->index != index) drawMenuRow(list, row, index);
        prev = row->prev;
        base = row->next->index - 2;
        index = base + list->count;
        if (prev->index != index) drawMenuRow(list, prev, index);
    }
    if (step >= 0) {
        if (obj->offsetY >= limit << 8) ADVANCE();
    } else {
        if (obj->offsetY <= limit << 8) ADVANCE();
    }
    return 2;
}
