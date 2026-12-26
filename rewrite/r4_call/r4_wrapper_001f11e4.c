/* GT PSP EBOOT 0x001f11e4 - straight-line wrapper with 1 call(s). */
#include "r4_call.h"

void r4_tgt_001e0aec(void *object, u32 value2);

void r4_wrapper_001f11e4(void * a0, void * a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    r4_tgt_001e0aec(a0, gt_u32_from_ptr(a1));
    GT_STORE_P(((R4CallP0 *)(a0))->f_0 , r4_data_004cbb80);
    ((R4CallW20 *)(a0))->f_20 = ((R4CallW14c *)(a1))->f_14c;
}
