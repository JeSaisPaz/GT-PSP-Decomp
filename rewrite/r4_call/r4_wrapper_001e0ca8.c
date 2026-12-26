/* GT PSP EBOOT 0x001e0ca8 - straight-line wrapper with 1 call(s). */
#include "r4_call.h"

u32 r4_tgt_001fa3f4(void * a0, void * a1, void * a2, void * a3);

u32 r4_wrapper_001e0ca8(void * a0, void * a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    GT_STORE_P(((R4CallP0 *)(a0))->f_0 , r4_data_004cb8b0);
    return r4_tgt_001fa3f4(a0, a1, a2, a3);
}
