#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>
#include <string.h>


#define cpu_frequency  1000000000U



uint32_t estimate_ddr_bandwidth_mbps(
    void* scratch_buf,
    size_t buf_size,
    uint32_t iterations,
    uint32_t (*get_cycle_count)(void))
{
   uint32_t end_cycles,start_cycles,elapsed_cycles;
   uint64_t total_bytes=1;
   double time,bandwidth; 
   uint8_t  dst[buf_size];

   if(iterations==0)
   return 0;

   start_cycles=get_cycle_count();

   memcpy(dst,scratch_buf,buf_size);

   for(int i=0;i<sizeof(dst);i++)
   {
       total_bytes=total_bytes*dst[i];
   }

   end_cycles=get_cycle_count();

   elapsed_cycles=end_cycles-start_cycles;

   time=elapsed_cycles / cpu_frequency;

   bandwidth = total_bytes / time;

   return bandwidth;
}


uint32_t read_cycle_count(void)
{
    uint32_t counter_value=34;
    printf("reads the cycle count");
    return counter_value;
}



int main()
{
    uint32_t result;
    uint8_t scratch_buf[]={1,2,3,4,5,6,7,8};
    result=estimate_ddr_bandwidth_mbps(scratch_buf,8,3,read_cycle_count);
    return 0;
}