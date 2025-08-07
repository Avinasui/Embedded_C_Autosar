#include "can_hdr.h"
can_frame can_bus;
int main(){
    can_frame frame1;
    can_frame frame2;

    can_init(&frame1);
    can_set_param(&frame1, 0b00000010, 0b01010001,0, 8, 1000);
    can_data(&frame1,4);

    can_init(&frame2);
    can_set_param(&frame2, 0b00000010, 0b01010000, 0, 8, 2000); //010 0101 0000 250
    can_data(&frame2,5);

    can_arbitrate(&frame1,&frame2);
    
    if(can_bus.can_rtr == 0) {
        can_print(&can_bus);
    } 
    else{
        //Do Nothing
    }
    
    can_receive(&can_bus);
    
    return 0;

}