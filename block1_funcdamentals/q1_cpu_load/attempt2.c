#include <stdio.h>
#include <stdint.h>
#include <stddef.h>



typedef struct{
uint64_t idle_ticks;
uint64_t total_ticks;
}Coresnapshot;


uint32_t calculate_load_percentage(const Coresnapshot* prev,const Coresnapshot* current){
uint64_t delta_total_ticks=((current->total_ticks)-(prev->total_ticks));
uint64_t delta_idle_ticks=((current->idle_ticks)-(prev->idle_ticks));
if(delta_total_ticks==0)
{
    return 0;
}
uint64_t cpu_load_delta=(delta_total_ticks-delta_idle_ticks)*100UL;
uint64_t cpuload_perct=cpu_load_delta/delta_total_ticks;

return (uint32_t)cpuload_perct;
}



int main()
{
    Coresnapshot var_prev,var_current;
    Coresnapshot* previous=&var_prev;
    Coresnapshot* current=&var_current;
    previous->idle_ticks=91;
    previous->total_ticks=97;

    current->idle_ticks=93;
    current->total_ticks=100;

    uint32_t result=calculate_load_percentage(&var_prev,&var_current);
    printf("the cpu load percentage is %u",result);
    return 0;
}