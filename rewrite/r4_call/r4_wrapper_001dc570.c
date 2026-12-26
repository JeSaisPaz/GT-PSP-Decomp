/* GT PSP EBOOT 0x001dc570 - straight-line wrapper with 3 call(s). */
#include "r4_call.h"

u32 r4_tgt_001e0c24(u32 a0, u32 a1, void * a2, void * a3);
u32 r4_tgt_003304e0(void * a0, u32 a1, void * a2, void * a3);
u32 r4_tgt_0033057c(void * a0, u32 a1, void * a2, void * a3);

u32 r4_wrapper_001dc570(u32 a0, u32 a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    volatile u32 t1;
    t1 = r4_tgt_003304e0(r4_data_004f15fc, a1, a2, a3);
    (void)t1;
    volatile u32 t2;
    t2 = r4_tgt_001e0c24(a0, a1 + 0x20c, a2, a3);
    (void)t2;
    volatile u32 t3;
    t3 = r4_tgt_0033057c(r4_data_004f15fc, a1, a2, a3);
    (void)t3;
    return a0;
}
