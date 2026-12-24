#include <stdio.h>
#include <stdint.h>


typedef struct
{
    uint8_t buffer[5];
    uint8_t head;
    uint8_t tail;
    uint8_t count;
}circular_buffer_t;



bool circular_buffer_init(circular_buffer_t *ptr)
{
    for(size_t i=0;i<4;i++)
    {
        ptr->buffer[i]=0;
    }
    ptr->head=0;
    ptr->tail=0;
    return true;
}


bool is_empty(circular_buffer_t *ptr)
{
    return (ptr->count==0);
}


bool is_full(circular_buffer_t *ptr,uint8_t size)
{
    return (ptr->count==size);
}

bool circular_buffer_read(circular_buffer_t *ptr,uint8_t size,uint8_t* data)
{
    if(is_empty(ptr))
    return false;
    *data=ptr->buffer[ptr->head];
    ptr->head=(ptr->head+1)%size;
    ptr->count--;
    return true;
}


bool circular_buffer_write(circular_buffer_t *ptr,uint8_t size, uint8_t data)
{
    if(is_full(ptr,size))
    return false;
    ptr->buffer[ptr->tail]=data;
    ptr->tail=(ptr->tail+1)%size;
    ptr->count++;
    return true;
}


int main()
{
    circular_buffer_t cb;
    uint8_t data;
    circular_buffer_init(&cb);
    circular_buffer_write(&cb,5,'A');
    circular_buffer_write(&cb,5,'B');
    circular_buffer_write(&cb,5,'C');
    circular_buffer_write(&cb,5,'D');
    circular_buffer_write(&cb,5,'E');
    circular_buffer_write(&cb,5,'F');
    circular_buffer_read(&cb,5,&data);
    for(int i=0;i<4;i++)
    {
        printf("\nvalue of buffer[%d] is %c",i,cb.buffer[i]);
    }
    return 0;
}