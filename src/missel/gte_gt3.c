#include "../shared/gte_packet.h"

U *gsColorGT3(U *data, U verts, U *buf, int len, int volatile shift, Order *volatile table) {
    PACKET_REGISTERS("$6","$7");
    START_BATCH(INDEX(7));
    do {
        GTE_VERTICES(x,y,z);
        GTE_RUN("rtpt");
        in += 9; KEEP(in);
        INDEX(7);
        GTE_STATUS(31,status); GTE_OP("nop");
        if (status < 0) goto advance; /* FAKE(goto): advance even for clipped faces */
        GTE_OP("nclip"); GTE_READ(24,status); GTE_OP("nop");
        if (status <= 0) goto advance; /* FAKE(goto): advance even for clipped faces */
        GTE_OP("avsz3");
        GTE_READ(7,bucket);
        GTE_OP("nop");
        LINK_PACKET(9);
        GTE_STORE(12,out,8);
        GTE_STORE(13,out,20);
        GTE_STORE(14,out,32);
advance:
        out += 20; KEEP(out);
    } while (--count);
finish:
    KEEP(in);
    ret = in; KEEP(ret);
    return ret;
}

U *gsUnlitGT3(U *data, U verts, U normals, U *buf, int volatile len, int volatile shift, Order *volatile table) {
    PACKET_REGISTERS("$7","$24");
    START_BATCH(GOURAUD(4));
    do {
        GTE_VERTICES(x,y,z);
        GTE_RUN("rtpt");
        in += 7; KEEP(in);
        GOURAUD(4);
        GTE_STATUS(31,status); GTE_OP("nop");
        if (status < 0) goto advance; /* FAKE(goto): advance even for clipped faces */
        GTE_OP("nclip"); GTE_READ(24,status); GTE_OP("nop");
        if (status <= 0) goto advance; /* FAKE(goto): advance even for clipped faces */
        GTE_OP("avsz3");
        GTE_READ(7,bucket);
        GTE_OP("nop");
        LINK_PACKET(9);
        GTE_STORE(12,out,8);
        GTE_STORE(13,out,20);
        GTE_STORE(14,out,32);
advance:
        out += 20; KEEP(out);
    } while (--count);
finish:
    KEEP(in);
    ret = in; KEEP(ret);
    return ret;
}
