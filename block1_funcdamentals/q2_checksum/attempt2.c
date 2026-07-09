#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>


typedef struct
{
uint8_t version;
uint16_t patch;
uint32_t firmware;
}payload_t;


void serialize(payload_t* ptr,uint8_t* data)
{

size_t idx=0;

data[idx++]=(ptr->version);

data[idx++]=(ptr->patch) & 0xFF;
data[idx++]=((ptr->patch)>>8) & 0xFF;


data[idx++]=(ptr->firmware) & 0xFF;
data[idx++]=((ptr->firmware)>>8U) & 0xFF;
data[idx++]=((ptr->firmware)>>16U) & 0xFF;
data[idx++]=((ptr->firmware)>>24U) & 0xFF;

for(int i=0;i<7;i++)
{
printf("\ndata[%d]= %x",i,data[i]);
}

}


uint16_t pdu_checksum(const uint8_t* data,size_t len)
{
uint16_t sum=0;  ///missed initialisation on first attempt this may lead to unintended behaviour
for(int i=0;i<7;i++)
{
sum+=data[i];
}
return sum;
}


bool pdu_validate(const uint8_t* buf,size_t  len,uint16_t expected)
{
if(buf!=NULL)
{
    uint16_t sum=0;             ///missed initialisation this may lead to unintended behaviour
    for (int i = 0; i < 7; i++)
    {
        sum += buf[i];
    }
    if(expected==sum)
    return true;
}
}


int main()
{
payload_t var;
var.version=0x12;
var.patch=0x1122;
var.firmware=0x1122ffff;
payload_t* ptr=&var;
size_t length=sizeof(payload_t);
uint8_t buffer[length];
serialize(&var,buffer);
uint16_t result=pdu_checksum(buffer,7);
printf("\nthe checksum is %u",result);
bool p=pdu_validate(buffer,length,result);
if(p==1)
{
    printf("checksum validated pass");
}
else
{
    printf("checksum fail");
}
}
