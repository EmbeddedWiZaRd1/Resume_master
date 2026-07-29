#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>
#include <string.h>


#define cpu_frequency  1,000,000,000U



uint32_t estimate_ddr_bandwidth_mbps(
    void* scratch_buf,
    size_t buf_size,
    uint32_t iterations,
    uint32_t (*get_cycle_count)(void))
{
   uint32_t end_cycles,start_cycles,elapsed_cycles;
   uint64_t total_bytes=1;
   uint32_t time,bandwidth; 
   void* dst[buf_size];

   if(iterations==0)
   return 0;

   start_cycles=get_cycle_count();

   memcpy(dst,scratch_buf,sizeof(scratch_buf));

   for(int i=0;i<sizeof(dst);i++)
   {
       total_bytes=total_bytes*dst[i];
   }

   time=elapsed_cycles / cpu_frequency;

   bandwidth = total_bytes / time;
}