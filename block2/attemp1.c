#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

uint8_t buf[10];
uint8_t buf_pdu[10] = {0x10, 0x11, 0xff, 0xab, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06};

typedef enum
{
    OUT_OF_BOUNDS_ERROR
}error_t;

uint32_t pdu_read_u32_le(const uint8_t *buf,
                         size_t offset,
                         size_t buf_len)
{
    if (buf == NULL || (offset + 4 > buf_len))
        return OUT_OF_BOUNDS_ERROR;

    uint32_t value = 0;

    value = ((buf[offset]) | (buf[offset + 1] << 8) | (buf[offset + 2] << 16) | (buf[offset + 3] << 24));
    return value;
}

uint16_t pdu_read_u16_le(const uint8_t *buf,
                         size_t offset,
                         size_t buf_len)
{
    if (buf == NULL || (offset + 2 > buf_len))
        return OUT_OF_BOUNDS_ERROR;

    uint16_t value = 0;

    value = ((buf[offset]) | (buf[offset + 1] << 8));
    return value;
}

void pdu_write_u32_le(uint8_t *buf,
                      size_t offset,
                      size_t buf_len,
                      uint32_t val)
{

    if (buf == NULL || (offset + 4 > buf_len))
        return OUT_OF_BOUNDS_ERROR;

    buf[offset] = val;
    buf[offset + 1] = val >> 8;
    buf[offset + 2] = val >> 16;
    buf[offset + 3] = val >> 24;
    for (int i = 0; i < 10; i++)
    {
        printf("buf[%d]=%x", i, buf[i]);
    }
}

int main()
{
    printf("the pdu_read value is %x", pdu_read_u32_le(&buf_pdu[0], 6, 10));
    printf("the pdu_read value is %x", pdu_read_u16_le(&buf_pdu[0], 1, 10));
    pdu_write_u32_le(&buf[0], 0, 10, 0x12345678);

    return 0;
}