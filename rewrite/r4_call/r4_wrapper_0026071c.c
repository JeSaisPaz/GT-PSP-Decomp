/* GT PSP EBOOT 0x0026071c - straight-line wrapper with 2 call(s). */
#include "r4_call.h"

u32 r4_tgt_002579ec(void * a0, void * a1, void * a2, void * a3);
u32 r4_tgt_00260554(void * a0, void * a1, void * a2, void * a3);

u32 r4_wrapper_0026071c(void * a0, void * a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    GT_STORE_P(((R4CallP0 *)(a0))->f_0 , r4_data_004cebb0);
    volatile u32 t1;
    t1 = r4_tgt_002579ec((u8 *)a0 + 3, a1, a2, a3);
    (void)t1;
    return r4_tgt_00260554(a0, a1, a2, a3);
}
