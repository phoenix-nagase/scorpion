#include "sequence.h"

typedef struct {
    short attack, decay, level, sustain, release;
    short attackMode, sustainMode, releaseMode, descending;
} Envelope;

extern int readToneAttributes(short, short, short, SequenceTone *);
extern int writeToneAttributes(short, short, short, SequenceTone *);
extern void decodeToneEnvelope(unsigned short, unsigned short, Envelope *);
extern void encodeToneEnvelope(Envelope *, unsigned short *, unsigned short *);
extern void resumeSoundDriver(void);
extern void startSoundDriver(void);
extern int setReverbMode(short);
extern void setReverbDepth(short, short);
extern void setReverbFeedback(short);
extern void setReverbDelay(short);

void applyToneParameter(short bank, short program, short index, SequenceTone tone,
                        Envelope env, short parameter, unsigned char value) {
    readToneAttributes(bank, program, index, &tone);
    switch (parameter) {
    case 0:
        tone.priority = value;
        writeToneAttributes(bank, program, index, &tone);
        break;
    case 1:
        tone.mode = value;
        writeToneAttributes(bank, program, index, &tone);
        if (value == 0) resumeSoundDriver();
        else if (value == 1) break;
        else if (value == 2) break;
        else if (value == 3) break;
        else if (value == 4) startSoundDriver();
        break;
    case 2:
        tone.minNote = value;
        writeToneAttributes(bank, program, index, &tone);
        break;
    case 3:
        tone.maxNote = value;
        writeToneAttributes(bank, program, index, &tone);
        break;
    case 4:
        decodeToneEnvelope(tone.adsr1, tone.adsr2, &env);
        env.attackMode = 0;
        env.attack = value;
        encodeToneEnvelope(&env, (unsigned short *)&tone.adsr1, (unsigned short *)&tone.adsr2);
        writeToneAttributes(bank, program, index, &tone);
        break;
    case 5:
        decodeToneEnvelope(tone.adsr1, tone.adsr2, &env);
        env.attackMode = 1;
        env.attack = value;
        encodeToneEnvelope(&env, (unsigned short *)&tone.adsr1, (unsigned short *)&tone.adsr2);
        writeToneAttributes(bank, program, index, &tone);
        break;
    case 6:
        decodeToneEnvelope(tone.adsr1, tone.adsr2, &env);
        env.decay = value;
        encodeToneEnvelope(&env, (unsigned short *)&tone.adsr1, (unsigned short *)&tone.adsr2);
        writeToneAttributes(bank, program, index, &tone);
        break;
    case 7:
        decodeToneEnvelope(tone.adsr1, tone.adsr2, &env);
        env.level = value;
        encodeToneEnvelope(&env, (unsigned short *)&tone.adsr1, (unsigned short *)&tone.adsr2);
        writeToneAttributes(bank, program, index, &tone);
        break;
    case 8:
        decodeToneEnvelope(tone.adsr1, tone.adsr2, &env);
        env.sustainMode = 0;
        env.sustain = value;
        encodeToneEnvelope(&env, (unsigned short *)&tone.adsr1, (unsigned short *)&tone.adsr2);
        writeToneAttributes(bank, program, index, &tone);
        break;
    case 9:
        decodeToneEnvelope(tone.adsr1, tone.adsr2, &env);
        env.sustainMode = 1;
        env.sustain = value;
        encodeToneEnvelope(&env, (unsigned short *)&tone.adsr1, (unsigned short *)&tone.adsr2);
        writeToneAttributes(bank, program, index, &tone);
        break;
    case 10:
        decodeToneEnvelope(tone.adsr1, tone.adsr2, &env);
        env.releaseMode = 0;
        env.release = value;
        encodeToneEnvelope(&env, (unsigned short *)&tone.adsr1, (unsigned short *)&tone.adsr2);
        writeToneAttributes(bank, program, index, &tone);
        break;
    case 11:
        decodeToneEnvelope(tone.adsr1, tone.adsr2, &env);
        env.releaseMode = 1;
        env.release = value;
        encodeToneEnvelope(&env, (unsigned short *)&tone.adsr1, (unsigned short *)&tone.adsr2);
        writeToneAttributes(bank, program, index, &tone);
        break;
    case 12:
        decodeToneEnvelope(tone.adsr1, tone.adsr2, &env);
        if (value && value < 64) env.descending = 0;
        else if (value >= 64 && value < 128) env.descending = 1;
        encodeToneEnvelope(&env, (unsigned short *)&tone.adsr1, (unsigned short *)&tone.adsr2);
        writeToneAttributes(bank, program, index, &tone);
        break;
    case 13:
        decodeToneEnvelope(tone.adsr1, tone.adsr2, &env);
        tone.vibratoTime = value;
        encodeToneEnvelope(&env, (unsigned short *)&tone.adsr1, (unsigned short *)&tone.adsr2);
        writeToneAttributes(bank, program, index, &tone);
        break;
    case 14:
        decodeToneEnvelope(tone.adsr1, tone.adsr2, &env);
        tone.portamentoWidth = value;
        encodeToneEnvelope(&env, (unsigned short *)&tone.adsr1, (unsigned short *)&tone.adsr2);
        writeToneAttributes(bank, program, index, &tone);
        break;
    case 15:
        setReverbMode(value);
        break;
    case 16:
        setReverbDepth(value, value);
        break;
    case 17:
        setReverbFeedback(value);
        break;
    case 18:
    case 19:
        setReverbDelay(value);
        break;
    case 20:
    case 21:
    case 22:
        break;
    }
}
