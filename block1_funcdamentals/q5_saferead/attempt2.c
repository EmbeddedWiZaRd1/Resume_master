#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>


typedef enum {
         SENSOR_OK,
         SENSOR_ERR_NULL,
         SENSOR_ERR_TIMEOUT,
         SENSOR_ERR_CHECKSUM
     } SensorResult;

typedef struct
{
    uint8_t addr;
    uint8_t*output_val;
    uint8_t retries;
}reg_t;

bool checksum_check(void)
{
    printf(" - ");
    return true;
}

bool read_hardware_sensor(void)
{
    printf(" _ ");
    return true;
}
     
     
  SensorResult read_sensor_register(
         uint8_t  reg_addr,
         uint8_t* out_val,
         uint8_t  max_retries)
         {
             uint8_t counter=0;
             if(out_val==NULL)
             {
                 return SENSOR_ERR_NULL;
             }
            
             if(read_hardware_sensor()==1)
             {
                 {
                    if(checksum_check()==1)
                    {
                        return SENSOR_OK ;
                    }
                    else
                    {
                        return SENSOR_ERR_CHECKSUM;
                    }
                 }
             }
             else
             {
                for(uint8_t i=0;i<max_retries;i++)
                {
                        if(read_hardware_sensor())
                        {
                        return SENSOR_OK ;  
                        break;
                        }
                        else
                        
                 }
                 
                return SENSOR_ERR_TIMEOUT;
                 
             }
         }


int main()
{
    printf("Hello World");
    reg_t var;
    var.addr=0x40;
    uint8_t my_data[]={1,2,3};
    var.output_val=my_data;
    var.retries=3;
    SensorResult result=read_sensor_register(0x40,my_data,3);

    return 0;
}
