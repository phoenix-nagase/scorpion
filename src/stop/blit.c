#include "stop_menu.h"

extern int MoveImage(GpuRect *, int, int);

void blitStopRow(StopList *list, StopRow *row, int index) {
    GpuRect rect;
    row->index = index;
    if (index >= 0 && index < list->width) {
        if (index < 16) {
            rect.x = 640;
            rect.y = index * 16;
        } else {
            rect.x = 704;
            rect.y = (index - 16) * 16;
        }
        rect.w = 64;
        rect.h = 16;
        MoveImage(&rect, row->rect.x, row->rect.y);
        row->state = 1;
    } else {
        row->state = 0;
    }
}
