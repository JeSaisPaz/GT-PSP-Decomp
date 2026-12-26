/* GT PSP EBOOT 0x00260668 - straight-line wrapper with 1 call(s). */
#include "r4_call.h"

void r4_tgt_002604fc(void *object, u8 value2, void *value3);

void r4_wrapper_00260668(void * a0, u32 a1, void * a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    r4_tgt_002604fc(a0, 0x1c, gt_ptr_from_u32(a1));
    GT_STORE_P(((R4CallP0 *)(a0))->f_0 , r4_data_004cecf0);
}
