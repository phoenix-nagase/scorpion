void fillMapSteps(short *out, short steps, short start, short end) {
    short i, value, error;
    short sign;
    register short dy __asm__("$7"); /* FAKE(asm): preserve doubled distance */
    register short delta __asm__("$8"); /* FAKE(asm): keep the doubled increment in t0 */
    if (steps <= 0) {
        *out = end;
        return;
    }
    if (end > start) sign = 1;
    else sign = -1;
    delta = (end - start) * (sign + sign);
    value = start;
    error = -steps;
    dy = steps * 2;
    for (i = 0; i <= steps; i++) {
        out[i] = value;
        error += delta;
        while (error >= 0) {
            value += sign;
            error -= dy;
        }
    }
}
