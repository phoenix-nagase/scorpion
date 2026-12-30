extern int gDifficulty, gFlightProbePoints[];
extern int checkFlightTerrain(int *, int *, int, int *), checkFlightObstacles(int *, int *, int, int *);
extern void playSoundCueAlt(int, int, int), stopSoundCue(int), createGlow(int, int, int);

#define FIELD(off) p[(off) / 4]

void updateActiveFlight(int *object) {
    /* FAKE(asm): preserve the original register allocation */
    register int *p __asm__("$16") = object;
    register int side __asm__("$17");
    register int hit __asm__("$18");
    register int *pos __asm__("$19") = p + 18;
    register int value __asm__("$2");
    register int cueId __asm__("$4");
    register int left __asm__("$5");
    int point[4];

    hit = checkFlightTerrain(pos, gFlightProbePoints, 3, point);
    side = hit & 15;
    if (side == 15) {
        hit = checkFlightObstacles(pos, gFlightProbePoints, 3, point);
        side = hit & 15;
    }
    hit &= 240;
    hit >>= 4;
    if (side != 15) {
        if (gDifficulty) FIELD(68) = 0;
        else FIELD(68) -= 50;
        if (FIELD(68) <= 0) {
            FIELD(0x10c) = 8;
            FIELD(0x198) = side;
            FIELD(0x168) = 0;
            switch (side) {
            case 0:
                FIELD(0x180) = 1024;
                playSoundCueAlt(26, 127, 127);
                __asm__(""); /* FAKE(asm): preserve load and argument order */
                break;
            case 1:
                FIELD(0x180) = 40960;
                playSoundCueAlt(26, 0, 127);
                __asm__(""); /* FAKE(asm): preserve load and argument order */
                break;
            case 2:
                FIELD(0x180) = -40960;
                playSoundCueAlt(26, 127, 0);
                __asm__("" : : "r"(hit)); /* FAKE(asm): preserve load and argument order */
                break;
            }
        } else {
            createGlow(point[0], point[1], point[2]);
            FIELD(0x10c) = 3;
            value = FIELD(0x130);
            FIELD(0x130) = 0;
            FIELD(0x114) = 0;
            FIELD(0x164) = value;
            switch (side) {
            case 0:
                if (hit == 15) FIELD(0x14c) = 1;
                else FIELD(0x14c) = hit;
                stopSoundCue(19);
                cueId = 19;
                left = 100;
                goto cue; /* FAKE(goto): preserve the shared control path */
            case 1:
                FIELD(0x14c) = hit == 15 ? 2 : 1;
                stopSoundCue(19);
                cueId = 19;
                left = 10;
cue:
                playSoundCueAlt(cueId, left, 100);
                __asm__("" : : "r"(side)); /* FAKE(asm): preserve load and argument order */
                break;
            case 2:
                FIELD(0x14c) = hit == 15 ? 3 : 1;
                stopSoundCue(19);
                playSoundCueAlt(19, 100, 10);
                break;
            }
        }
    }
}
