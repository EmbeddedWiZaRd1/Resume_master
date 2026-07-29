C10. From your perf_stats — implement DDR bandwidth
     estimator using memory copy benchmark.

     uint32_t estimate_ddr_bandwidth_mbps(
         void*    scratch_buf,
         size_t   buf_size,
         uint32_t iterations,
         uint32_t (*get_cycle_count)(void));

     Requirements:
     → Copy scratch_buf to itself (or second buffer)
     → Measure cycles before and after
     → Calculate MB/s from cycles and CPU frequency
     → Handle zero iterations



keyconcept:
    DDR Bandwidth
    memcpy()
    CPU Cycle Counter
    CPU Frequency
    Total Bytes Copied
    Converting to MB/s




    this is basically a benchmarking concept,which means  in simple terms distance/time=speed,sped is the bench mark,
    in cpu terms distance is the memory copied and timer is nothing but the cpu cycle

Total bytes copied = buf_size × iterations

Elapsed time       = elapsed_cycles / cpu_freq_hz

Bandwidth          = bytes / time


the algorithm:
if iterations == 0:
       return 0

start_cycles = get_cycle_count()

repeat iterations:
       memcpy(destination, source, buf_size)

end_cycles = get_cycle_count()

elapsed_cycles = end - start

total_bytes = buf_size * iterations

time = elapsed_cycles / cpu_frequency

bandwidth = total_bytes / time

return bandwidth in MB/s




attempt1.c

mistakes

1. void* dst[buf_size];-> represents a An array of buf_size number of void* pointers.


  2. memcpy(dst,scratch_buf,sizeof(scratch_buf));

   this will not return the size of scratch_buf because scratch_buf is a pointer.in short Since scratch_buf is passed as a pointer, the array size information is lost. The function must receive the buffer size separately as an argument."

3.#define cpu_frequency  1,000,000,000U->1000000000U


4. startcylcecount->transfer memory->endcyclecount

5.memcpy is needed for multiple iterations,not only once

attempt2.c
mistakes

int main()
{
    uint32_t result;
    scratch_buf={1,2,3,4,5,6,7,8};
    result=estimate_ddr_bandwidth_mbps(&scratch_buf,8,3,)
    return 0;
}

scratch_buf->no type defined here

according to api defination 
     uint32_t estimate_ddr_bandwidth_mbps(
         void*    scratch_buf,
         size_t   buf_size,
         uint32_t iterations,
         uint32_t (*get_cycle_count)(void));

the fourth parameter expectes a function since its passing a function pointer 