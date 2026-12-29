#ifndef CAMPAIGN_H
#define CAMPAIGN_H

typedef struct {
    int options[3];
    unsigned short bindings[2][4][14];
    int data[6];
    int field11C;
    int progress[5];
    int count, index;
    unsigned char ids[16];
    int otherCount, otherIndex;
    unsigned char otherIds[16];
    int secondaryCount;
    unsigned char secondaryIds[32];
    int field1A4, field1A8;
    unsigned char flags[18];
    short checksum;
} SaveSlot;

typedef struct {
    int unknown[5];
    int options[3];
    unsigned short bindings[2][4][14];
    int data[6];
    int field118, field11C;
    int field120, field124, field128, field12C, field130, field134;
    int progress[5];
    int field14C;
    int count, index;
    unsigned char ids[16];
    int otherCount, otherIndex;
    unsigned char otherIds[16];
    int secondaryCount;
    unsigned char secondaryIds[32];
    int field1A4, field1A8;
    unsigned char flags[18];
} CampaignState;

short saveSlotChecksum(const unsigned short *);

#endif
