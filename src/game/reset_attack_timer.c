extern int gAttackTimer;

void resetAttackTimer(int *obj) {
    obj[15] = 0;
    gAttackTimer = 3000;
}
