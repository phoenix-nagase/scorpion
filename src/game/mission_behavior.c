extern int gDifficulty, gMissionError;
extern int runPilotAction(int *), doMissionActionTwo(int *), doMissionActionOne(int *);
extern int finishManeuver(void), crashWideAircraft(int *), crashAircraft(int *);
extern int weavePilot(int *), runRangedAction(int *), runAttackPass(int *), choosePursuit(int *);
extern int spinCrashPilot(int *), crashMissionPilot(int *), spinDownPilot(int *);

#define FIELD(off) p[(off) / 4]
#define TABLE(n) (((int *)FIELD(0x120))[n])
#define ADVANCE() do { \
    if (value < 0) value += 3; \
    temp = FIELD(0x120); \
    value >>= 2; \
    value <<= 2; \
    value += temp; \
} while (0)

void initMissionBehavior(int *p, unsigned mode) {
    static void *const states[] = {&&zero, &&one, &&two, &&three, &&four, &&five, &&one};
    /* FAKE(asm): preserve the original register allocation */
    register int value __asm__("$2");
    register int temp __asm__("$3");

    value = gDifficulty;
    temp = 0x801f3000;
    FIELD(0x120) = temp;
    value <<= 2;
    value += temp;
    value = *(int *)value;
    ADVANCE();
    FIELD(0x120) = value;
    value = 6;
    __asm__("" : "=r"(value) : "0"(value)); /* FAKE(asm): preserve load and argument order */
    if ((unsigned)value < mode) goto error; /* FAKE(goto): preserve the shared control path */
    value = mode << 2;
    goto **(void **)((char *)states + value); /* FAKE(goto): reproduce the indexed state dispatch */
one:
    if (mode == 6) {
        value = TABLE(6);
        goto common; /* FAKE(goto): preserve the shared control path */
    }
    value = TABLE(1);
    goto common; /* FAKE(goto): preserve the shared control path */
two:
    value = TABLE(2);
    goto common; /* FAKE(goto): preserve the shared control path */
five:
    value = TABLE(5);
    ADVANCE();
    temp = FIELD(36);
    FIELD(0x120) = value;
    FIELD(0x17c) = (int)runPilotAction;
    FIELD(0x180) = (int)doMissionActionTwo;
    FIELD(0x184) = (int)doMissionActionTwo;
    FIELD(0x188) = (int)doMissionActionTwo;
    FIELD(0x18c) = (int)finishManeuver;
    FIELD(0x190) = (int)doMissionActionOne;
    if (temp == 17 || temp == 21) {
        value = (int)crashWideAircraft;
        goto finish; /* FAKE(goto): preserve the shared control path */
    }
    value = (int)crashAircraft;
    goto finish; /* FAKE(goto): preserve the shared control path */
three:
    value = TABLE(3);
    goto common; /* FAKE(goto): preserve the shared control path */
four:
    value = TABLE(4);
    ADVANCE();
    FIELD(0x120) = value;
    FIELD(0x17c) = (int)weavePilot;
    FIELD(0x180) = (int)runRangedAction;
    FIELD(0x184) = (int)runAttackPass;
    FIELD(0x188) = (int)choosePursuit;
    FIELD(0x18c) = (int)finishManeuver;
    value = (int)spinCrashPilot;
    FIELD(0x190) = value;
    goto finish; /* FAKE(goto): preserve the shared control path */
error:
    gMissionError = 0x103;
zero:
    value = TABLE(0);
common:
    ADVANCE();
    FIELD(0x120) = value;
    FIELD(0x17c) = (int)runPilotAction;
    FIELD(0x180) = (int)runRangedAction;
    FIELD(0x184) = (int)runAttackPass;
    FIELD(0x188) = (int)choosePursuit;
    FIELD(0x18c) = (int)finishManeuver;
    FIELD(0x190) = (int)crashMissionPilot;
    value = (int)spinDownPilot;
finish:
    FIELD(0x194) = value;
}
