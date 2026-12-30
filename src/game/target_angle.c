extern void getAimAngles(void *, void *, int *);

int checkTargetAngle(char *pilot, char *target, int threshold) {
    /* FAKE(asm): preserve the original register allocation */
    register int limit __asm__("$16") = threshold;
    register int yaw __asm__("$2");
    int angles[2];

    getAimAngles(pilot + 72, target + 72, angles);
    yaw = angles[1];
    if (yaw < 0) yaw = -yaw;
    return yaw > limit;
}
