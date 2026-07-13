#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>


typedef volatile uint32_t* Reg32;
typedef volatile const uint32_t* RegRO32;



volatile uint32_t fake_reg = 0xABCD1111;

Reg32 r=&fake_reg;


uint32_t reg_read(RegRO32 r){
    return *r;
}


void     reg_write(Reg32 r, uint32_t val){
    *r=val;
    printf("\nThe new value of r is %x",*r);
}
     void     reg_set_bits(Reg32 r, uint32_t mask)
     {
        *r |= mask;

     }
     void     reg_clear_bits(Reg32 r, uint32_t mask)
     {
        *r &= ~mask;
     }
     bool reg_wait_set(RegRO32 r,
                           uint32_t mask,
                           uint32_t timeout_us)
                           {

                            for(size_t count=0;count<timeout_us;count++)
                            {
                            if((*r&mask)==mask)
                            {
                                return true;
                            }
                            }

                            return false;
                           }


int main()
{
printf("testing reg_read value is %x",reg_read(r));
reg_write(r,0x44556677);
reg_clear_bits(r, 0x0000000F);
printf("reg_read new value is %x",reg_read(r));
return 0;
}