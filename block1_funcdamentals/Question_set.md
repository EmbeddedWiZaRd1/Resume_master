Beginner:
Q1.  You wrote fault handling code in C on Cortex-A72.
     What is the difference between uint8_t and unsigned char?
     Why did you choose uint8_t for your protocol fields
     over plain int?

Q2.  In your VersionMsg protocol header you have fields
     of different sizes. What is struct padding?
     Draw the memory layout of this struct:
     typedef struct {
         uint8_t  msg_id;
         uint32_t version;
         uint8_t  checksum;
     } VersionMsg;
     What is sizeof this struct on ARM?

Q3.  You integrated fault detection for MAX25601A
     illumination sensor. When you read a sensor register
     over I2C and store it in a variable — should that
     variable be volatile? Why or why not?

Q4.  In your fault framework you have FaultState enum.
     What is the underlying type of an enum in C?
     What is the difference between:
     typedef enum { A, B } MyEnum;
     and
     typedef enum { A=0, B=1 } MyEnum;
     Which did you use and why?

Q5.  You wrote debouncing logic for fault detection.
     What data type did you use for the debounce counter?
     What happens if that counter is uint8_t and reaches
     255 and you add 1?
     How did you protect against this?
intermidiate:
Q6.  In your header-payload protocol between R5F and A72
     you serialize a struct into a byte buffer.
     What is wrong with this approach:
     VersionMsg msg = {...};
     memcpy(shared_buf, &msg, sizeof(msg));
     List every assumption this makes that can break.

Q7.  Your perf_stats measures CPU load across cores.
     You store load as percentage. What type did you use?
     Show how integer division truncates:
     uint32_t load = (busy_ticks / total_ticks) * 100;
     What is the correct calculation and why?

Q8.  In your fault framework you eliminate ad-hoc error
     handling. What is the difference between:
     returning error codes vs using output parameters
     vs using global error state?
     Which approach is MISRA preferred and why?

Q9.  You worked with PDU Com Router. A PDU is a
     Protocol Data Unit — essentially a byte buffer
     with a defined layout. How do you safely access
     field at byte offset 3 of a PDU buffer
     without violating strict aliasing?

Q10. In your inter-core protocol you have acknowledgement
     handling. What is the difference between:
     while(ack_flag == 0) {}
     and
     while(*(volatile uint8_t*)ack_flag == 0) {}
     What does the compiler do to the first version
     at -O2 optimization? Show in assembly terms.
Advanced:
Q11. You built perf_stats to measure DDR bandwidth.
     DDR bandwidth measurement involves reading
     hardware performance counters.
     On Cortex-A72 these are memory mapped registers.
     What qualifiers must the pointer have?
     What happens if you read a counter register twice
     in a loop without volatile?
     Show the compiler optimization that breaks it.

Q12. Your fault framework runs on A72 which has
     L1/L2 cache. You store fault flags in DDR.
     The R5F writes a fault flag and A72 reads it.
     Without any special handling what will A72 read
     and why? Explain at hardware level.

Q13. In your protocol you cast between pointer types.
     Specifically casting PDU byte buffer to VersionMsg*.
     What is strict aliasing rule?
     Does this cast violate it?
     What does gcc -fstrict-aliasing do?
     What is the correct MISRA-safe way to do this?

Q14. You wrote a custom protocol absent from TI SDK.
     When your protocol struct is placed in shared memory
     at address 0x40004004 — is that address
     guaranteed to be aligned for uint32_t access?
     What is the alignment requirement on ARM Cortex?
     What happens on unaligned access on A72?

Q15. Your fault handling framework is "traceable" per
     your resume. In C what mechanisms exist for
     compile-time traceability?
     What is _Static_assert and how would you use it
     to validate your protocol struct at compile time?
Coding:
C1.  From your perf_stats work — implement CPU load
     calculation correctly.

     typedef struct {
         uint64_t idle_ticks;
         uint64_t total_ticks;
     } CoreSnapshot;

     uint32_t calculate_load_percent(
         const CoreSnapshot* prev,
         const CoreSnapshot* curr);

     Requirements:
     → No integer division truncation
     → Handle total_ticks == 0
     → Handle prev > curr (counter rollover)
     → Result clamped 0-100
     → const correct

C2.  From your protocol work — implement safe
     uint16_t checksum for PDU payload.

     uint16_t pdu_checksum(
         const uint8_t* data,
         size_t         len);

     bool pdu_validate(
         const uint8_t* buf,
         size_t         len,
         uint16_t       expected);

     Requirements:
     → No overflow
     → NULL check
     → MISRA style — no implicit conversions

C3.  From your VersionMsg protocol — implement
     endian-safe field packing.

     void pack_version_msg(
         uint8_t        msg_id,
         uint32_t       version,
         const uint8_t* payload,
         uint8_t        payload_len,
         uint8_t*       out_buf,
         size_t         out_len);

     Requirements:
     → No struct cast to byte pointer
     → Manual field-by-field packing
     → Little endian for multi-byte fields
     → Buffer overflow protection

C4.  From your fault detection work — implement
     a compile-time validated configuration header.

     /* config.h */
     #define DEBOUNCE_THRESHOLD_MS    50U
     #define MAX_DTC_ENTRIES          32U
     #define FAULT_RING_BUFFER_SIZE   16U
     #define VERSION_TIMEOUT_MS       100U

     Add _Static_assert for each:
     → Debounce 1-1000ms
     → Max DTC 1-255
     → Ring buffer power of 2
     → Timeout greater than debounce

C5.  From your sensor fault detection —
     implement safe register read with retry.

     typedef enum {
         SENSOR_OK,
         SENSOR_ERR_NULL,
         SENSOR_ERR_TIMEOUT,
         SENSOR_ERR_CHECKSUM
     } SensorResult;

     SensorResult read_sensor_register(
         uint8_t  reg_addr,
         uint8_t* out_val,
         uint8_t  max_retries);

     Requirements:
     → NULL check on out_val
     → Retry on failure up to max_retries
     → Return specific error code
     → No implicit conversions