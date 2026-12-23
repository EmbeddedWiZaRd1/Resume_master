#include <stdio.h>
#include <stdint.h>


typedef struct
{
    uint8_t buffer[5];
    uint8_t head;
    uint8_t tail;
    uint8_t count;
    bool    init_flag;
}circular_buffer_t;



bool circular_buffer_init(circular_buffer_t *ptr)
{
    ptr->init_flag=false;
    ptr->buffer[5]={0};
    ptr->head;
    ptr->tail;
    ptr->init_flag=true;
}




int main()
{
    circular_buffer_+{}
}