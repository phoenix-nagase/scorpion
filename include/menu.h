#ifndef MENU_H
#define MENU_H

#include "campaign.h"

typedef struct {
    unsigned int unknown[9];
    int option;
} MenuItem;

typedef struct {
    unsigned int flags;
    unsigned int rest[3];
} MenuEntry;

extern CampaignState *gSharedState;

#endif
