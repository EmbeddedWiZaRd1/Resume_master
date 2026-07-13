From your serialization work — implement
     correct PDU field accessor.

     /* Safe unaligned read — no strict aliasing violation */
     uint32_t pdu_read_u32_le(const uint8_t* buf,
                               size_t         offset,
                               size_t         buf_len);

     uint16_t pdu_read_u16_le(const uint8_t* buf,
                               size_t         offset,
                               size_t         buf_len);

     void pdu_write_u32_le(uint8_t* buf,
                           size_t   offset,
                           size_t   buf_len,
                           uint32_t val);

     Requirements:
     → No type punning via pointer cast
     → Bounds check before every access
     → Little endian byte order
     → Return 0 on bounds violation


# C6 - PDU Serialization/Deserialization Notes

## General
- `uint8_t *buf` represents a serialized byte stream (PDU buffer).
- Use `uint8_t *` to safely access one byte at a time (works even for unaligned data).
- Never cast `uint8_t *` to `uint32_t *` (strict aliasing + alignment issues).

## Endianness
- Little-endian:
  - LSB stored at lowest address.
  - Example:
    - Value = 0x12345678
    - buf[offset]     = 0x78
    - buf[offset + 1] = 0x56
    - buf[offset + 2] = 0x34
    - buf[offset + 3] = 0x12

## Read API
- Read bytes individually.
- Build value using left shifts.
- Example idea:
  - B0 << 0
  - B1 << 8
  - B2 << 16
  - B3 << 24
- Combine using bitwise OR (`|`).

## Write API
- Split `uint32_t` into bytes.
- Extract bytes using right shifts.
- Assign bytes to buffer in little-endian order.
- Explicit cast to `uint8_t` is preferred in embedded/MISRA code.

## Bounds Checking
- Always check:
  - `buf != NULL`
  - Enough bytes remain in buffer.
- Read/Write of N bytes:
  - Valid starting offset = `buf_len - N`
  - Condition to reject:
    - `offset + N > buf_len`
- Example:
  - buf_len = 8
  - Read 4 bytes
  - Valid offsets: 0,1,2,3,4
  - Offset 5 is invalid (needs index 8).

## Common Mistakes
- ❌ Wrong bounds comparison (`<=` instead of `>`).
- ❌ Testing with single `uint8_t` instead of `uint8_t[]`.
- ❌ Forgetting to return reconstructed value.
- ❌ Printing return value of a `void` function.
- ❌ `return 0;` inside a `void` function.
- ❌ Mixing up left shift (read) and right shift (write).

## Testing
- Read API:
  - Pass known byte array.
  - Verify reconstructed integer.
- Write API:
  - Call function.
  - Inspect/print buffer contents.
  - Don't expect a return value.

## Interview Tips
- Think in terms of "remaining bytes" instead of formulas.
- Explain *why* the maximum valid offset is `buf_len - bytes_to_read`.
- Serialization = bytes → integer.
- Deserialization = integer → bytes.
