#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include "types.h"

#include "../src/gamevs/controls.c"
#include "../src/gamevs/release.c"
#include "../src/gamevs/view.c"
#include "../src/gamevs/order.c"
#include "../src/gamevs/flash.c"
#include "../src/gamevs/drift.c"
#include "../src/gamevs/gun.c"

#include "../src/gamevs/spawn.c"

u8 gObjectKinds[4] = {0, 0, 17, 0};
OrderEntry gObjectOrder[4];
int gViewMode, gTargetView, gViewedObject;
VersusFlightObject *gFlightObjects[65];
static VersusFlightObject objects[65];

u8 gFlightPad[16] = {0, 0x41, 0xff, 0xfe};
u8 gSecondFlightPad[16] = {0, 0x41, 0xff, 0xfd};
u8 gTwistCenters;
int gUseNegcon, gSecondUseNegcon, gFlightButtons, gPreviousButtons, gPressedButtons;

static void test_controls(void) {
    readFlightControls();
    assert(gFlightButtons == 0x20001 && gPressedButtons == 0x20001);
    readFlightControls();
    assert(!gPressedButtons);
    gFlightPad[1] = gSecondFlightPad[1] = 0x23;
    u8 fallback = (u8)(unsigned long)&gTwistCenters;
    gTwistCenters = fallback ^ 0xff;
    gFlightPad[4] = gSecondFlightPad[4] = gTwistCenters;
    readFlightControls();
    assert(!gFlightButtons && !gPressedButtons);
    assert(gFlightPad[4] == fallback && gSecondFlightPad[4] == fallback);
    gUseNegcon = gSecondUseNegcon = 1;
    gFlightPad[7] = 184;
    gSecondFlightPad[7] = 185;
    readFlightControls();
    assert(gPressedButtons == 0x60001);
    gFlightPad[7]++;
    readFlightControls();
    assert(gFlightButtons == 0x60005 && gPressedButtons == 4);
}

int main(void) {
    test_controls();
    ViewTarget view = {{0}, 4};
    assert(offsetof(VersusFlightObject, active) == 0x30);
    for (int i = 0; i <= 64; i++) gFlightObjects[i] = &objects[i];
    objects[0].active = 1;
    objects[2].active = 1;
    objects[2].type = 2;
    objects[3].active = 1;
    objects[64].active = 1;
    toggleViewTarget(&view);
    assert(gViewMode == 1 && gTargetView == 1 && view.target == -1);
    view.target = 6;
    toggleViewTarget(&view);
    assert(gViewMode == 2 && gTargetView == 1 && gViewedObject == 3);
    toggleViewTarget(&view);
    assert(gViewMode == 2 && gTargetView == 1 && gViewedObject == 64);
    toggleViewTarget(&view);
    assert(!gViewMode && !gTargetView && gViewedObject == 65);
    assert(view.target == 6);
    toggleViewTarget(&view);
    toggleViewTarget(&view);
    assert(gViewMode == 2 && gTargetView == 1 && gViewedObject == 3);
    objects[64].active = 0;
    toggleViewTarget(&view);
    assert(!gViewMode && !gTargetView && gViewedObject == 65);
    gViewMode = 3;
    toggleViewTarget(&view);
    assert(gViewMode == 3 && !gTargetView && gViewedObject == 65);
    objects[1].order = 1;
    objects[2].order = 2;
    objects[3].order = 3;
    gObjectOrder[0].index = 1;
    gObjectOrder[1].index = 3;
    gObjectOrder[1].value = 12;
    assert(reserveObjectSlot(2, 2) == 1);
    assert(gObjectOrder[2].index == 3 && gObjectOrder[2].value == 12);
    Effect e = {0};
    e.active = 1;
    updateFlash(&e);
    assert(e.r == 48);
    for (int i = 0; i < 12; i++) updateFlash(&e);
    assert(!e.r && !e.g && !e.b && e.active);
    updateFlash(&e);
    assert(!e.active);
    e.step = 0;
    updateDriftingEffect(&e);
    updateDriftingEffect(&e);
    assert(e.frame == 9 && e.scaleX == 0x2100 && e.scaleY == 0x2000);
    VersusAircraft player = {0};
    startGunBurst(&player);
    assert(player.burst == 4);
    PlacementVector pos = {4, 5, 6}, rot = {-1, -2, -3};
    placeSpecialObject(2, 3, 2, 4, 5, 6, &pos, &rot);
    assert(objects[2].model == 226 && objects[2].active == 17);
    assert(objects[2].position.y == 5 && objects[2].rotation.z == -3);
    placeObject(2, 12, 1, 9, 0, 0, 0, &rot, &pos);
    assert(objects[2].model == 9 && objects[2].active == 12);
    assert(objects[2].position.y == -2 && objects[2].rotation.z == 6);
    assert(offsetof(VersusFlightObject, health) == 0x44);
    objects[4].index = 4;
    objects[4].target = 3;
    objects[4].parent = 5;
    objects[4].active = 1;
    objects[3].child = 7;
    objects[5].count = 2;
    releaseLinkedObject(&objects[4]);
    assert(objects[3].child == 7 && objects[5].count == 2);
    assert(!objects[4].active && objects[4].health == -1 && objects[4].target == -1);
    puts("GAMEVS tests passed");
    return 0;
}
