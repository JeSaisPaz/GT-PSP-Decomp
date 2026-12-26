/* GT PSP EBOOT 0x00216968 - straight-line wrapper with 2 call(s). */
#include "r4_call.h"

u32 r4_tgt_002cbfc4(void * a0, void * a1, void * a2, void * a3);
u32 r4_tgt_00324dc4(void * a0, void * a1, void * a2, void * a3);

u32 r4_wrapper_00216968(void * a0, void * a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    GT_STORE_P(((R4CallP0 *)(a0))->f_0 , r4_data_004cc698);
    volatile u32 t1;
    t1 = r4_tgt_00324dc4((u8 *)a0 + 0x68, a1, a2, a3);
    (void)t1;
    return r4_tgt_002cbfc4(a0, a1, a2, a3);
}
