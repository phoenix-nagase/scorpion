#ifndef ROWS_H
#define ROWS_H

#include "menu_script.h"

typedef struct MenuRow {
    struct MenuRow *prev;
    struct MenuRow *next;
    int active;
    int index;
    short x;
    short y;
    int unknown[3];
    short width;
    short rest[13];
} MenuRow;

typedef struct {
    int lineCount;
    int unknown;
    const unsigned char **lines;
    int count;
    MenuRow *rows;
} MenuList;

extern int drawMenuRow(MenuList *list, MenuRow *row, int index);

#endif
