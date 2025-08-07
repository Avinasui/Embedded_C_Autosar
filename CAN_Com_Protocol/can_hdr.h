#ifndef CAN_HDR_H
#define CAN_HDR_H

#include <stdio.h>
#include <stdint.h>
typedef unsigned char can_t;

typedef struct can_frames{
    struct {
        can_t can_id_l:8;
        can_t can_id_h:3;
    } can_id; //11 bits

    can_t can_rtr:1; 
    can_t can_ide:1; 
    can_t can_res:1; 
    can_t can_dlc:4; 
   
    can_t data[8];

    unsigned int crc; 
    can_t crc_delimiter:1;
    can_t ack:1;
    can_t ack_delimiter:1;
}can_frame; 

extern can_frame can_bus;
void can_init(can_frame *frame);
void can_set_param(can_frame *frame, can_t id_h, can_t id_l, can_t rtr, can_t dlc, unsigned cr);
can_frame can_arbitrate(can_frame *frame1, can_frame *frame2);
void can_data(can_frame *frame, can_t data_offset);

void can_receive(can_frame *can_bus);
void can_print(can_frame *can_bus);

#endif 