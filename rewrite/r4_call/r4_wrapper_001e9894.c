/* GT PSP EBOOT 0x001e9894 - straight-line wrapper with 1 call(s). */
#include "r4_call.h"

u32 r4_tgt_001fa990(void * a0, void * a1, void * a2, void * a3);

u32 r4_wrapper_001e9894(void * a0, void * a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    GT_STORE_P(((R4CallP38 *)(a0))->f_38 , r4_data_004c49b0);
    GT_STORE_P(((R4CallP0 *)(a0))->f_0 , r4_data_004c4758);
    return r4_tgt_001fa990(a0, a1, a2, a3);
}
