#include "can_hdr.h"

void can_init(can_frame *frame) {
    frame->can_id.can_id_l = 0;
    frame->can_id.can_id_h = 0;
    frame->can_rtr = 0;
    frame->can_ide = 0;
    frame->can_res = 0;
    frame->can_dlc = 0;
    for(int i = 0; i < 8; i++) {
        frame->data[i] = 0;
    }
    frame->crc = 0;
    frame->crc_delimiter = 0;
    frame->ack = 0;
    frame->ack_delimiter = 0;
}

void can_set_param(can_frame *frame, can_t id_h, can_t id_l, can_t rtr, can_t dlc, unsigned int cr) {
    frame->can_id.can_id_h = id_h;
    frame->can_id.can_id_l = id_l;
    frame->can_rtr = rtr;
    frame->can_ide = 0;
    frame->can_res = 0;
    frame->can_dlc = dlc;
    frame->crc=cr;
    frame->crc_delimiter=1;
}

void can_data(can_frame *frame, can_t data_offset){
    for(int i=0;i<frame->can_dlc;i++){
        frame->data[i]=i+data_offset;
    }
}

can_frame can_arbitrate(can_frame *frame1,  can_frame *frame2){ //can frame arbitrations and send
    uint16_t id1 = (frame1->can_id.can_id_h << 8) | frame1->can_id.can_id_l;
    uint16_t id2 = (frame2->can_id.can_id_h << 8) | frame2->can_id.can_id_l;
    printf("Arbitrating frames with IDs: %X and %X\n", id1, id2);
    if(id1 < id2) {
        printf("Frame 1 Won Arbitration \nSending frame in bus\n");
        can_bus=*frame1;
    }
    else{
        can_bus=*frame2;
        printf("Frame 2 Won Arbitration \nSending frame in bus\n");

    }
    return can_bus; // Return the winning frame
}

