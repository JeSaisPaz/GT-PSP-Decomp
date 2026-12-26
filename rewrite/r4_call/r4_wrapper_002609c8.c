/* GT PSP EBOOT 0x002609c8 - straight-line wrapper with 2 call(s). */
#include "r4_call.h"

u32 r4_tgt_002579ec(void * a0, void * a1, void * a2, void * a3);
u32 r4_tgt_00260554(void * a0, void * a1, void * a2, void * a3);

u32 r4_wrapper_002609c8(void * a0, void * a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    GT_STORE_P(((R4CallP0 *)(a0))->f_0 , r4_data_004cea20);
    volatile u32 t1;
    t1 = r4_tgt_002579ec((u8 *)a0 + 0xc, a1, a2, a3);
    (void)t1;
    return r4_tgt_00260554(a0, a1, a2, a3);
}
