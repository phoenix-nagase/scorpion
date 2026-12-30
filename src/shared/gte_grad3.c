#include "gte_packet.h"

U *gsColorG3(U *data, U verts, U *buf, int len, int volatile shift, Order *volatile table) {
    PACKET_REGISTERS("$6","$7");
    START_BATCH(INDEX(4));
    do {
        GTE_VERTICES(x,y,z);
        GTE_RUN("rtpt");
        COLOR(20);
        GTE_LOAD(21,in,8); GTE_LOAD(22,in,12);
        in += 6; KEEP(in);
        INDEX(4);
        CLIP();
        GTE_OP("avsz3");
        GTE_READ(7,bucket);
        GTE_STORE(20,out,4);
        GTE_STORE(21,out,12);
        GTE_STORE(22,out,20);
        GTE_STORE(12,out,8);
        GTE_STORE(13,out,16);
        GTE_STORE(14,out,24);
        LINK_PACKET(6);
        out += 7; KEEP(out);
    } while (--count);
finish:
    RETURN_PACKET();
}

U *gsUnlitG3(U *data, U verts, U normals, U *buf, int volatile len, int volatile shift, Order *volatile table) {
    PACKET_REGISTERS("$7","$24");
    START_BATCH(GOURAUD(2));
    do {
        GTE_VERTICES(x,y,z);
        GTE_RUN("rtpt");
        COLOR(20);
        in += 5; KEEP(in);
        GOURAUD(2);
        CLIP();
        GTE_OP("avsz3");
        GTE_READ(7,bucket);
        GTE_OP("nop");
        LINK_PACKET(6);
        GTE_STORE(20,out,4);
        GTE_STORE(20,out,12);
        GTE_STORE(20,out,20);
        GTE_STORE(12,out,8);
        GTE_STORE(13,out,16);
        GTE_STORE(14,out,24);
        out += 7; KEEP(out);
    } while (--count);
finish:
    RETURN_PACKET();
}
