#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

typedef struct
{
    uint8_t data_pdu[12];
    uint8_t flag;
}shared_mem;


typedef struct
{
    uint32_t fault_id;
    uint32_t dtc;
    uint32_t timestamp;
} FaultEvent;



uint8_t data[12];
void pducom_send(const uint8_t *buf, size_t len);
void r5f_send_fault_event(const FaultEvent* e,shared_mem* p);
//void serialise_r5f_structure(const FaultEvent* e);

void r5f_send_fault_event(const FaultEvent* ptr,shared_mem* p)
{

size_t idx=0;

data[idx++]=(ptr->fault_id) & 0xFF;
data[idx++]=((ptr->fault_id)>>8U) & 0xFF;
data[idx++]=((ptr->fault_id)>>16U) & 0xFF;
data[idx++]=((ptr->fault_id)>>24U) & 0xFF;

data[idx++]=(ptr->dtc) & 0xFF;
data[idx++]=((ptr->dtc)>>8U) & 0xFF;
data[idx++]=((ptr->dtc)>>16U) & 0xFF;
data[idx++]=((ptr->dtc)>>24U) & 0xFF;

data[idx++]=(ptr->timestamp) & 0xFF;
data[idx++]=((ptr->timestamp)>>8U) & 0xFF;
data[idx++]=((ptr->timestamp)>>16U) & 0xFF;
data[idx++]=((ptr->timestamp)>>24U) & 0xFF;


for(int i=0;i<12;i++)
{
    p->data_pdu[i]=data[i];
}

for(int i=0;i<12;i++)
{
    printf("\ndata_pdu[%d]= %x",i,p->data_pdu[i]);
}


}




int main()
{
FaultEvent var;
FaultEvent *ptr=&var;
var.fault_id=0x10001000u;
var.dtc=0xcb0000ae;
var.timestamp=0x10000000u;
shared_mem var_mem;
shared_mem* p=&var_mem;
r5f_send_fault_event(&var,&var_mem); 
return 0;
}