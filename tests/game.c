#include <assert.h>
#include <stddef.h>
#include <stdio.h>

#include "../src/game/controls.c"
#include "../src/game/release.c"
#include "../src/shared/multiply.c"
#include "../src/game/view.c"
#include "../src/game/wait.c"

#include "../src/game/target.c"
#include "../src/game/gun.c"
#include "../src/game/drift.c"

#include "../src/game/speed.c"
#include "../src/game/threat.c"
#include "../src/game/reset.c"
#include "../src/game/count.c"
#include "../src/game/bonus.c"
#include "../src/game/unlock.c"

FlightObject *gFlightObjects[64];
FlightObject gObjects[63];
SmallObject gSmallObjects[32];
SpeedLimits gSpeedLimits[1] = {{32000, 1000, {0}}};
int gDifficulty, gNearestThreat, gWingmanEnabled;
s8 gDestroyedTargets[73], gSurvivingTargets[73];
int gMissionIndex, gMissionMode, gCampaignStage, gMissionFactorA, gMissionFactorB;
u8 gMissionFlags[18];
u8 *gDiscBase;
u8 gFlightPad[8];
int gUseNegcon, gFlightButtons, gPreviousButtons, gPressedButtons;
u8 gTwistCenter;
int gViewMode, gTargetView;

static void poll(int held, int pressed) {
    readFlightControls();
    assert(gFlightButtons == held);
    assert(gPreviousButtons == held);
    assert(gPressedButtons == pressed);
}

static void test_controls(void) {
    u8 *pad = gFlightPad;
    pad[1] = 0x41;
    pad[2] = 0x7F;
    pad[3] = 0xFE;
    poll(0x8001, 0x8001);
    poll(0x8001, 0);
    pad[2] = 0xFF;
    pad[3] = 0xFC;
    poll(3, 2);
    pad[3] = 0xFF;
    poll(0, 0);
    pad[3] = 0xFE;
    poll(1, 1);
    gUseNegcon = 1;
    poll(0, 0);

    pad[1] = 0x23;
    pad[4] = 17;
    pad[7] = 184;
    poll(1, 1);
    pad[7] = 185;
    poll(5, 4);
    pad[7] = 255;
    poll(5, 0);
    assert(pad[4] == 17);
    gUseNegcon = 0;
    gTwistCenter = 93;
    poll(0, 0);
    assert(pad[4] == 93);

    pad[1] = 0x41;
    for (unsigned buttons = 0; buttons <= 0xFFFF; buttons++) {
        pad[2] = (u8)~(buttons >> 8);
        pad[3] = (u8)~buttons;
        poll(buttons, buttons & ~(buttons - 1u));
    }
    pad[1] = 0xFF;
    poll(0, 0);
    assert(pad[4] == 93);
}

static void test_toggle(void) {
    ViewTarget view = {{0}, 7};
    assert(offsetof(ViewTarget, target) == 12);
    toggleViewTarget(&view);
    assert(gViewMode == 1 && gTargetView == 1 && view.target == -1);
    view.target = 8;
    toggleViewTarget(&view);
    assert(!gViewMode && !gTargetView && view.target == 8);
    gViewMode = 2;
    gTargetView = 1;
    toggleViewTarget(&view);
    assert(!gViewMode && !gTargetView && view.target == 8);
}

static void test_wait(void) {
    Script s = {0};
    assert(offsetof(Script, state) == 0x118);
    assert(offsetof(Script, remaining) == 0x138);
    for (int frames = 0; frames <= 120; frames++) {
        for (int i = 0; i < frames; i++) {
            assert(waitFrames(&s, i ? 999 : frames) == 0);
            assert(s.state == 1 && s.remaining == frames - i - 1);
        }
        assert(waitFrames(&s, frames ? 999 : 0) == 2);
        assert(!s.state && !s.remaining);
    }
    s.state = 7;
    s.remaining = 15;
    assert(waitFrames(&s, 5) == 0);
    assert(!s.state && s.remaining == 15);
    assert(waitFrames(&s, -1) == 0);
    assert(s.state == 1 && s.remaining == -2);
}

static void test_targeting(void) {
    FlightObject objects[64] = {0};
    Aircraft player = {0};
    Effect e = {0};
    assert(sizeof(e) == 0xA4);
    for (int i = 0; i < 64; i++) gFlightObjects[i] = &objects[i];
    objects[1].active = objects[63].active = 1;
    objects[1].type = 2;
    assert(!isTargetSaturated(0));
    objects[1].type = 1;
    assert(isTargetSaturated(0));
    objects[1].target = 1;
    assert(!isTargetSaturated(1));
    objects[63].target = 1;
    assert(isTargetSaturated(1));
    objects[63].index = 63;
    objects[63].parent = 1;
    objects[1].child = 63;
    objects[1].count = 1;
    releaseLinkedObject(&objects[63]);
    assert(objects[1].child == -1 && !objects[1].count);
    assert(!objects[63].active && objects[63].target == -1 && objects[63].health == -1);
    releaseLinkedObject(&objects[63]);
    assert(!objects[1].count);
    startGunBurst(&player);
    assert(player.burst == 4);
    e.firstFrame = 3;
    e.active = 1;
    e.timer = 42;
    e.dx = 2;
    updateDriftingEffect(&e);
    assert(e.scaleX == 42 && e.scaleY == 42 && e.frame == 3);
    for (int i = 0; i < 16; i++) {
        assert(e.active);
        updateDriftingEffect(&e);
    }
    assert(!e.active && e.x == 32);
}

static void test_speed(void) {
    Aircraft plane = {0};
    assert(offsetof(Aircraft, burst) == 0x12C);
    assert(offsetof(Aircraft, acceleration) == 0x148);
    plane.speed = 5000;
    plane.acceleration = 100;
    approachFlightSpeed(&plane, 20000);
    assert(plane.speed == 5100 && plane.acceleration == 108);
    approachFlightSpeed(&plane, 5100 + 4096);
    assert(plane.speed == 9196 && !plane.acceleration);
    plane.state = 3;
    approachFlightSpeed(&plane, 0);
    assert(plane.speed == 5100 && plane.acceleration == 4096);
    approachFlightSpeed(&plane, -1000);
    approachFlightSpeed(&plane, -1000);
    assert(plane.speed == 1000);
    plane.speed = 31000;
    approachFlightSpeed(&plane, 50000);
    assert(plane.speed == 32000);
}

static void test_mission(void) {
    FlightObject slots[64] = {0};
    Campaign campaign = {0};
    assert(sizeof(FlightObject) == 0x19C && sizeof(SmallObject) == 0x128);
    for (int i = 0; i < 64; i++) gFlightObjects[i] = &slots[i];
    gWingmanEnabled = 1;
    resetMissionObjects();
    assert(slots[1].active == 23);
    slots[2].active = slots[2].health = slots[2].type = 1;
    slots[2].model = 5;
    slots[2].distance = 0x2001;
    gDifficulty = 2;
    findNearestThreat();
    assert(gNearestThreat == -1 && slots[2].flags == 3);
    gDifficulty = 1;
    findNearestThreat();
    assert(gNearestThreat == 2);
    gObjects[0] = gObjects[62] = slots[2];
    countInitialTargets();
    gObjects[62].health = 0;
    countDestroyedTargets();
    assert(gDestroyedTargets[5] == 1);
    slots[2].active = 19;
    clearTransientObjects();
    assert(!slots[2].active && slots[1].active == 23);

    gDiscBase = (u8 *)&campaign;
    gMissionMode = 2;
    gMissionIndex = 13;
    applyMissionBonuses();
    assert(gMissionFlags[14] && gMissionFactorA == 150 && gMissionFactorB == 80);
    gCampaignStage = 19;
    awardCampaignUnlocks();
    assert(campaign.unlocks == 0x40000);
    for (int i = 1; i < 18; i++) gMissionFlags[i] = 1;
    awardCampaignUnlocks();
    assert(campaign.unlocks == 0xC0000);
    gDifficulty = 2;
    awardCampaignUnlocks();
    assert(campaign.unlocks == 0xE0000);
}

int main(void) {
    assert(multiplyQ12(4097, 1) == 1);
    assert(multiplyQ12(-4097, 1) == -1);
    assert(multiplyQ12(3, -1365) == 0);
    assert(multiplyQ12(-2048, -4096) == 2048);
    test_speed();
    test_mission();
    test_targeting();
    test_controls();
    test_toggle();
    test_wait();
    puts("GAME tests passed");
    return 0;
}
