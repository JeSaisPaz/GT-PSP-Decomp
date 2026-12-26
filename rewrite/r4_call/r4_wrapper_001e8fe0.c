/* GT PSP EBOOT 0x001e8fe0 - straight-line wrapper with 1 call(s). */
#include "r4_call.h"

void r4_tgt_0018fdec(void *self, u32 value2);

void r4_wrapper_001e8fe0(void * a0, void * a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    r4_tgt_0018fdec(a0, 0);
    GT_STORE_P(((R4CallP38 *)(a0))->f_38 , r4_data_004c4ea0);
    GT_STORE_P(((R4CallP0 *)(a0))->f_0 , r4_data_004c4c48);
}
