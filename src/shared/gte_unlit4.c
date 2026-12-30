#include "gte_packet.h"

U *gsUnlitG4(U *data, U verts, U normals, U *buf, int volatile len, int volatile shift, Order *volatile table) {
    PACKET_REGISTERS("$7","$24");
    START_BATCH(GOURAUD(2));
    do {
        GTE_VERTICES(x,y,z);
        GTE_RUN("rtpt");
        COLOR(20);
        old = ((unsigned short *)in)[11];
        in += 6; KEEP(in);
        old <<= 3; KEEP(old); old += verts; KEEP(old);
        GOURAUD(2);
        GTE_STATUS(31,status); GTE_OP("nop");
        if (status < 0) continue;
        GTE_OP("nclip");
        GTE_VERTEX(old);
        GTE_READ(24,status); GTE_OP("nop");
        if (status <= 0) continue;
        GTE_STORE(12,out,8);
        GTE_STORE(13,out,16);
        GTE_STORE(14,out,24);
        GTE_RUN("rtps");
        GTE_STATUS(31,status); GTE_OP("nop");
        if (status < 0) continue;
        GTE_OP("avsz4");
        GTE_READ(7,bucket);
        GTE_OP("nop");
        LINK_PACKET(8);
        GTE_STORE(20,out,4);
        GTE_STORE(20,out,12);
        GTE_STORE(20,out,20);
        GTE_STORE(20,out,28);
        GTE_STORE(14,out,32);
        out += 9; KEEP(out);
    } while (--count);
finish:
    RETURN_PACKET();
}
