#include "gte_packet.h"

U *gsColorG4(U *data, U verts, U *buf, int len, int volatile shift, Order *volatile table) {
    PACKET_REGISTERS("$6","$7");
    START_BATCH(INDEX(5));
    do {
        GTE_VERTICES(x,y,z); GTE_RUN("rtpt");
        old = ((unsigned short *)in)[13]; b = (U)in; TWO(old,b);
        in += 7; KEEP(in);
        old <<= 3; KEEP(old); old += verts; KEEP(old);
        INDEX(5);
        GTE_STATUS(31,status); GTE_OP("nop");
        if (status < 0) continue;
        GTE_OP("nclip"); GTE_VERTEX(old);
        GTE_READ(24,status); GTE_OP("nop");
        if (status <= 0) continue;
        GTE_STORE(12,out,8);
        GTE_STORE(13,out,16);
        GTE_STORE(14,out,24);
        GTE_RUN("rtps");
        bucket = gGsFlag30; old = ((U *)b)[1]; TWO(bucket,old);
        bucket <<= 25; KEEP(bucket); old |= bucket; KEEP(old);
        bucket = ((U *)b)[2]; a = ((U *)b)[3]; TWO(bucket,a);
        out[1] = old; out[3] = bucket; out[5] = a; DONE();
        GTE_STATUS(31,status); GTE_OP("nop");
        if (status < 0) continue;
        GTE_OP("avsz4");
        old = ((U *)b)[4]; KEEP(old); GTE_READ(7,bucket);
        out[7] = old; GTE_STORE(14,out,32);
        LINK_PACKET(8);
        out += 9; KEEP(out);
    } while (--count);
finish:
    RETURN_PACKET();
}
