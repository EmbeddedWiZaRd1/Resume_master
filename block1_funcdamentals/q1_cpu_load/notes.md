/*implement cpu load calculation 

structure provided:
typedef struct{
uint64_t idle_ticks;
uint64_t total_ticks;
}Coresnapshot;

uint32_t calculate_load_percentage(const Coresnapshot* prev,const Coresnapshot* current);

API requirements@requirements
 No integer division truncation->
 what is it?



 Handle total ticks==0



 Handle prev > curr (counter rollover)



in range of 0-100

xxxxxxxxxxxxxxxxxxx

core logic of question->
1.
formula for load calculation=delta*100UL/total 

(1- idle_ticks/total_ticks)*100
1.truncation ->so for example total_ticks=10 and idle_ticks=7

SO IF WE DO 7/10 then decimel will be truncated so hence,we do is find delta 10-7 =3*100=300

then divide by total ticks 300/10=30 percnt

2.
roll over in unsigned integer behaves as a circular buffer so for uint8_t 254->255->0->1...

so automatically rollover is taken care..

3.
formula for cpu load for perf stats is

cpu load=(delta total-delta idle)/delta total *100

ATTEMPT1:
1.use formula 3 correctly
2.wrong handling of error return

api return is uint32_t but return -1 so out of range

two options a)either return bool 
b)return signed integer

3.floating point assigned to uint64_t   
var.idle_ticks = 70.5;

4.format specifier for printf in uint32_t written as %ul

5.Missed rollover handling..
uint64_t delta=current->total_ticks-current->idle_ticks;

what if idle>currrent..?

Underlying concepts:CPU utilization from snapshots
CPU Load=

(Δtotal−Δidle)×100/Δtotal


Attempt 2:
8/10 score
missed points:
1.NULL check for adress passing of variables
2.0-100 result clamping check

