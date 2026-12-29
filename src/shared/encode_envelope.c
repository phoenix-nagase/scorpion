typedef struct {
    short attack, decay, level, sustain, release;
    short attackMode, sustainMode, releaseMode, descending;
} Envelope;

void encodeToneEnvelope(Envelope *env, unsigned short *first, unsigned short *second) {
    short a = env->attackMode ? -32768 : 0;
    short b = env->sustainMode ? -32768 : 0;
    if (env->descending) b |= 0x4000;
    a = a | ((env->attack << 8) & 0x7F00) | ((env->decay << 4) & 0xF0) | (env->level & 15);
    b = b | ((env->sustain << 6) & 0x1FC0) | (env->release & 31);
    *first = a;
    *second = b;
}
