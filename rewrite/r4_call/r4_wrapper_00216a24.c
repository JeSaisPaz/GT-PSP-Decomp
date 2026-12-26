/* GT PSP EBOOT 0x00216a24 - straight-line wrapper with 2 call(s). */
#include "r4_call.h"

u32 r4_tgt_003304e0(void * a0, u32 a1, void * a2, void * a3);
u32 r4_tgt_0033057c(void * a0, u32 a1, void * a2, void * a3);

u32 r4_wrapper_00216a24(void * a0, u32 a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    volatile u32 t1;
    t1 = r4_tgt_003304e0((u8 *)a0 + 0x68, a1, a2, a3);
    (void)t1;
    ((R4CallW64 *)(a0))->f_64 = a1;
    return r4_tgt_0033057c((u8 *)a0 + 0x68, a1, a2, a3);
}
