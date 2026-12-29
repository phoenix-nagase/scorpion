typedef struct {
    short attack, decay, level, sustain, release;
    short attackMode, sustainMode, releaseMode, descending;
} Envelope;

void decodeToneEnvelope(unsigned short first, unsigned short second, Envelope *env) {
    env->attackMode = first & 0x8000;
    env->sustainMode = second & 0x8000;
    env->descending = second & 0x4000;
    env->releaseMode = second & 0x20;
    env->attack = (first >> 8) & 127;
    env->decay = (first >> 4) & 15;
    env->level = first & 15;
    env->sustain = (second >> 6) & 127;
    env->release = second & 31;
}
