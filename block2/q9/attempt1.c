#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>
#include <string.h>



typedef struct {
         volatile uint8_t  r5f_to_a72_ready;
         volatile uint8_t  a72_to_r5f_ack;
         volatile uint8_t  _pad[2];
         volatile uint8_t  version_buf[64];
         volatile uint32_t r5f_heartbeat;
         volatile uint32_t a72_heartbeat;
     } SharedRegion;

__attribute__((section(".shared_mem")))     
SharedRegion region;

SharedRegion *ptr=&region;
_Static_assert(offsetof(SharedRegion, r5f_to_a72_ready)==0,"r5f_to_a72_ready not at correct offset");
_Static_assert(offsetof(SharedRegion, a72_to_r5f_ack)==1,"a72_to_r5f_ack not at correct offset");
_Static_assert(offsetof(SharedRegion, _pad)==2,"_pad not at correct offset");
_Static_assert(offsetof(SharedRegion, version_buf)==4,"version_buf not at correct offset");
_Static_assert(offsetof(SharedRegion, r5f_heartbeat)==68,"r5f_heartbeat not at correct offset");
_Static_assert(offsetof(SharedRegion, a72_heartbeat)==72,"a72_heartbeat not at correct offset");



int main()
{
    memset(ptr, 0, sizeof(SharedRegion));
    return 0;
}