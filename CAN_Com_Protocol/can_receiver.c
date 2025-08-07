#include "can_hdr.h"

void can_receive(can_frame *can_bus){
    can_bus->ack=1;
    can_bus->ack_delimiter=1;
    if(can_bus->can_rtr==0){
        printf("Type of Frame : Data Frame\n");
        can_print(can_bus);
    }
    else{
        printf("Type of Frame : Remote Frame\n");
        printf("No data in the frame\n");
    }
}
void can_print(can_frame *can_bus){
    printf("Received Can frame\n");
    printf("Message ID: %X%02X\n",can_bus->can_id.can_id_h,can_bus->can_id.can_id_l);
    printf("Length of Data: %d\n",can_bus->can_dlc);
    printf("Data from the frame:\n");
    for(int i=0;i<can_bus->can_dlc;i++){
        printf("Byte %d : %02X\n",i,can_bus->data[i]);
    }
    printf("CRC of the frame : %04X\n",can_bus->crc);
    printf("Acknowledgement bit: %d\n",can_bus->ack);
}