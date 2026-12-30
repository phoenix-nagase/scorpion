typedef struct {
    int team, distance, pad08[7], model, pad28[2], active, pad34[4], health;
    int pad48[51], flags, pad118[43], target, pad1C8[128];
} ThreatFlight;

extern ThreatFlight *gFlightObjects[], gPlayerFlights[];
int opponentDistance(ThreatFlight *, ThreatFlight *);

void findNearestThreat(int player) {
    register int side __asm__("$16") = player; /* FAKE(asm): preserve register allocation */
    register ThreatFlight **objects __asm__("$17"); /* FAKE(asm): preserve register allocation */
    register int best __asm__("$18"); /* FAKE(asm): preserve register allocation */
    register int limit __asm__("$19"); /* FAKE(asm): preserve register allocation */
    int rival;
    register int value __asm__("$2"); /* FAKE(asm): preserve register allocation */
    register int flags __asm__("$3"); /* FAKE(asm): preserve register allocation */
    register int offset __asm__("$4"); /* FAKE(asm): preserve register allocation */
#define OPPONENT (*(ThreatFlight *)((char *)gPlayerFlights + offset))

    __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
    objects = gFlightObjects;
    __asm__("" : "=r"(objects), "=r"(side) : "0"(objects), "1"(side)); /* FAKE(asm): preserve load and argument order */
    best = -1;
    value = opponentDistance(objects[0], objects[1]);
    gPlayerFlights[0].distance = gPlayerFlights[1].distance = value;
    __asm__ volatile("" : : : "memory"); /* FAKE(asm): reload object fields */
    rival = !side;

    value = rival * 121;
    offset = value << 3;
    flags = OPPONENT.flags;
    value = 0xFFFF0000;
    flags &= value;
    OPPONENT.flags = flags;
    limit = 0x7FFF;
    if (OPPONENT.active && OPPONENT.health > 0 && !(value = limit < objects[rival]->distance)) {
        OPPONENT.flags = flags | 1;
        if (OPPONENT.distance < 10240)
            { value = flags | 3; OPPONENT.flags = value; }
        flags = gPlayerFlights[rival].model;
        if ((unsigned)(flags - 5) < 2 || flags == 7 || flags == 19) {
            if (gPlayerFlights[rival].distance > 8192)
                goto done; /* FAKE(goto): retain shared dispatch tails. */
        }
        best = rival;
    }
done:
    gPlayerFlights[side].target = best;
}
