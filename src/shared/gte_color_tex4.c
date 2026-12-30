#include "gte_packet.h"

U *gsColorGT4(U *data, U verts, U *buf, int len, int volatile shift, Order *volatile table) {
    PACKET_REGISTERS("$6","$7");
    START_BATCH(INDEX(9));
    do {
        GTE_VERTICES(x,y,z); GTE_RUN("rtpt");
        b = gGsFlag30; a = ((signed char *)in)[3]; TWO(b,a);
        b <<= 1; KEEP(b); a |= b; KEEP(a); b = in[5]; KEEP(b);
        a >>= 1; KEEP(a); a <<= 25; KEEP(a);
        b <<= 8; KEEP(b); b >>= 8; KEEP(b); a |= b; KEEP(a);
        GTE_WRITE(20,a); GTE_LOAD(21,in,24); GTE_LOAD(22,in,28); GTE_LOAD(6,in,32);
        old = ((unsigned short *)in)[21]; b = (U)in; TWO(old,b);
        in += 11; KEEP(in);
        old <<= 3; KEEP(old); old += verts; KEEP(old);
        INDEX(9);
        GTE_STATUS(31,status); GTE_OP("nop");
        if (status < 0) continue;
        GTE_OP("nclip"); GTE_VERTEX(old);
        GTE_READ(24,status); GTE_OP("nop");
        if (status <= 0) continue;
        GTE_STORE(12,out,8);
        GTE_STORE(13,out,20);
        GTE_STORE(14,out,32);
        GTE_RUN("rtps");
        old = ((U *)b)[1]; bucket = ((U *)b)[2]; TWO(old,bucket);
        GTE_STATUS(31,status); GTE_OP("nop");
        if (status < 0) continue;
        GTE_OP("avsz4");
        a = ((U *)b)[3]; KEEP(a);
        out[3] = old; out[6] = bucket; out[9] = a; DONE();
        old = ((U *)b)[4]; KEEP(old); GTE_READ(7,bucket);
        out[12] = old; GTE_STORE(14,out,44);
        GTE_STORE(20,out,4);
        GTE_STORE(21,out,16);
        GTE_STORE(22,out,28);
        GTE_STORE(6,out,40);
        LINK_PACKET(12);
        out += 13; KEEP(out);
    } while (--count);
finish:
    RETURN_PACKET();
}

U *gsUnlitGT4(U *data, U verts, U normals, U *buf, int volatile len, int volatile shift, Order *volatile table) {
    PACKET_REGISTERS("$7","$24");
    START_BATCH(GOURAUD(5));
    do {
        GTE_VERTICES(x,y,z); GTE_RUN("rtpt");
        old = ((unsigned short *)in)[17]; b = (U)in; TWO(old,b);
        in += 9; KEEP(in);
        old <<= 3; KEEP(old); old += verts; KEEP(old);
        GOURAUD(5);
        GTE_STATUS(31,status); GTE_OP("nop");
        if (status < 0) continue;
        GTE_OP("nclip"); GTE_VERTEX(old);
        GTE_READ(24,status); GTE_OP("nop");
        if (status <= 0) continue;
        GTE_STORE(12,out,8);
        GTE_STORE(13,out,16);
        GTE_STORE(14,out,24);
        GTE_RUN("rtps");
        old = ((signed char *)b)[3]; bucket = gGsFlag30; TWO(old,bucket);
        old &= 2; KEEP(old); bucket <<= 1; KEEP(bucket); old = bucket | old; KEEP(old);
        old <<= 24; KEEP(old); bucket = 0x2d808080; KEEP(bucket); bucket = old | bucket; KEEP(bucket);
        out[1] = old; DONE();
        old = ((U *)b)[1]; bucket = ((U *)b)[2]; TWO(old,bucket);
        GTE_STATUS(31,status); GTE_OP("nop");
        if (status < 0) continue;
        GTE_OP("avsz4");
        a = ((U *)b)[3]; KEEP(a);
        out[3] = old; out[5] = bucket; out[7] = a; DONE();
        old = ((U *)b)[4]; KEEP(old); GTE_READ(7,bucket);
        out[9] = old; GTE_STORE(14,out,32);
        LINK_PACKET(9);
        out += 10; KEEP(out);
    } while (--count);
finish:
    RETURN_PACKET();
}
