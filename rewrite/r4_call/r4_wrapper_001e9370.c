/* GT PSP EBOOT 0x001e9370 - straight-line wrapper with 1 call(s). */
#include "r4_call.h"

u32 r4_tgt_0018fecc(void * a0, void * a1, void * a2, void * a3);

u32 r4_wrapper_001e9370(void * a0, void * a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    GT_STORE_P(((R4CallP38 *)(a0))->f_38 , r4_data_004c4ea0);
    GT_STORE_P(((R4CallP0 *)(a0))->f_0 , r4_data_004c4c48);
    return r4_tgt_0018fecc(a0, a1, a2, a3);
}
