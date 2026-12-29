#include "rows.h"

int menuPopulateRows(MenuObject *item) {
    MenuList *list = item->parts;
    int slot = -(item->offsetY / 4096) % 17;
    MenuRow *row;
    int index;
    int i;

    if (slot < 0) {
        slot += list->count;
    }
    row = &list->rows[slot];
    index = item->offsetY / 4096 - 1;
    for (i = 0; i < list->count; i++) {
        drawMenuRow(list, row, index);
        row = row->next;
        index++;
    }
    ADVANCE();
    return 1;
}
