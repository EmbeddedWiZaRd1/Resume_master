Barrier-annotated PDU COM router send wrapper
void r5f_send_fault_event(const FaultEvent* e) — comment each barrier: what reordering prevented, compiler vs hardware, why at this exact position


/*my thought process-
r5f_send_fault_event for this function what i was thinking was that the strcutre sould be accessed here in this api,serialised and then the strcuture sould be stored in a shared memory buffer,then that buffere sould be send via pducom_send this api and then dmb() then a flag ,so a shared structure sould be there for shared memory buffer and flag.*/

theroy concepts learned:

memory barrier ->DMB()
DMB ensures that all explicit memory accesses issued before the barrier become globally observable before any memory accesses issued after the barrier. It enforces ordering, not completion

/* Serialize fault structure */
serialize_fault(shared_mem_buffer, &fault);

/* Ensure buffer writes are visible before notification */
dmb();

/* Notify the other core */
pducom_send(shared_mem_buffer, size);


so what happens is everything is put into  a  shared memory at same time instantly,at the consumer end it may happen that the flag/signal to read becomes available first but the shared data is yet not avaialble

attempt1:
mistakes
typedef struct
{
    uint32_t fault_id;
    uint32_t dtc;
    uint32_t timestamp;
} FaultEvent;

FaultEvent var;
FaultEvent *ptr;
ptr=&var;

var.fault_id=0x10001000u;
var.dtc=0xcb0000ae;
var.timestamp=0x10000000u;

in global scope structure member cant be assigned,it has to be in the scope of function itslef->main here

so basically everything before int main is file scope

assignments are not permitted in file scope so ptr=&var; this is not validd

so FaultEvent *ptr=&var; is valid in file scope


attemp2:
design model to follow
                 R5F PRODUCER
                     │
                     │ 
              FaultEvent *
                     │
                     ▼
                Serialize
                     │
                     ▼
              shared_mem.data_pdu
                     │
                     │
                    DMB
                     │
                     ▼
              shared_mem.flag = 1
                     │
                     │ IPC / notification
                     ▼
                 CONSUMER
                     │
                     ▼
             sees flag == 1
                     │
                     ▼
              reads PDU data


ATTEMP2 MISTAKES  :
1.flag sould be volatile

2.dmb is arm specific architecture

#define DMB() __asm__ volatile ("dmb sy" ::: "memory")

for x86 compilation

#define DMB() __atomic_thread_fence(__ATOMIC_SEQ_CST)