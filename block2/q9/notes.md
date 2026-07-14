 From your inter-core work — implement
     complete shared memory region layout.

     typedef struct {
         volatile uint8_t  r5f_to_a72_ready;
         volatile uint8_t  a72_to_r5f_ack;
         volatile uint8_t  _pad[2];
         volatile uint8_t  version_buf[64];
         volatile uint32_t r5f_heartbeat;
         volatile uint32_t a72_heartbeat;
     } SharedRegion;

     _Static_assert every field offset.
     Write accessor functions for each field.
     Write init function that zeros the region.
     Place at fixed address via attribute.



key concept:
->the key concept here is that shared memory is a agreed memory region between the two cores from beforehand and since there will be separate executable for each core The linker script for each core must map the shared region to the same physical address.then only that adress can be called a shared memory region

this is not same as global region,a global region can be defined in a core
but it will never be known to the other core since the linker of that core is not aware of this rgion...

->offset calculation from memory layout

offsetof(struct_name, member_name)
core idea is 


offset size                     variable 
0       1             r5f_to_a72_ready
1       1             a72_to_r5f_ack
2       2             _pad[2]
4       64            version_buf[64]   
68      4             r5f_heartbeat
72      4             a72_heartbeat

so for ex a72_heartbeat will start at 72 for instance and it is what we need to check in static_assert.



->to zero out all the structure member we have a ready made function memset(shared_region, 0, sizeof(SharedRegion));
shared_region pointer to the pointed strcuture object.


->to place the shared memory section at  a fixed adress we sould use this attribute
__attribute__((section(".shared_mem")))

to inspect this .shared_mem is placed in the adress space
__attribute__((section(".shared_mem")))     
SharedRegion region;
check with this command  readelf -S main

from output

 [26] .shared_mem       PROGBITS         0000000000004020  00003020
       000000000000004c  0000000000000000  WA       0     0     32

for a embedded target we will have a custom linker script which will place this shared_mem at the adress location we aspire like this 
.shared_mem 0x80000000 :
{
    *(.shared_mem)
}

then we will see this output

.shared_mem
Address: 0x80000000

here the linker is used of the linux itself

but lets test with a simple linker script

command to load the linker
gcc attempt1.c -T linker.ld -o main

subhankar@DESKTOP-1JNS6TJ:/mnt/d/architect_roadmap/gateway_sc_mnc/block2/q9$ nm main | grep region
0000000080000000 D region

so its loaded into 0000000080000000,since we loaded this region in linker
.shared_mem 0x80000000 :
    {
        *(.shared_mem)
    }