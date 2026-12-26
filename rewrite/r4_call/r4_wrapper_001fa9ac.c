/* GT PSP EBOOT 0x001fa9ac - straight-line wrapper with 1 call(s). */
#include "r4_call.h"

u32 r4_tgt_00209d40(void * a0, void * a1, void * a2, void * a3);

u32 r4_wrapper_001fa9ac(void * a0, void * a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    GT_STORE_P(((R4CallP38 *)(a0))->f_38 , r4_data_004c4738);
    GT_STORE_P(((R4CallP0 *)(a0))->f_0 , r4_data_004c44e0);
    return r4_tgt_00209d40(a0, a1, a2, a3);
}
