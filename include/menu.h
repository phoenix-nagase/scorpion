#ifndef MENU_H
#define MENU_H

typedef struct {
    unsigned int unknown[9];
    int option;
} MenuItem;

typedef struct {
    unsigned int unknown[5];
    int options[3];
} SharedState;

typedef struct {
    unsigned int flags;
    unsigned int rest[3];
} MenuEntry;

extern SharedState *gSharedState;

#endif
