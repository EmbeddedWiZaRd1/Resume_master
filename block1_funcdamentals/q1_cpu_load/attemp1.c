#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>



typedef struct{
uint64_t idle_ticks;
uint64_t total_ticks;
}Coresnapshot;


uint32_t calculate_load_percentage(const Coresnapshot* prev,const Coresnapshot* current)
{
if(current->total_ticks==0)
return -1;

uint64_t delta=current->total_ticks-current->idle_ticks;
uint32_t result=(delta*100UL)/current->total_ticks ;


return result;
}


int main()
{

Coresnapshot var;
var.idle_ticks=70.5;
var.total_ticks=0;

uint32_t cpu_load=calculate_load_percentage(&var,&var);

printf("the cpu load percentage is %ul",cpu_load);

return 0;
}