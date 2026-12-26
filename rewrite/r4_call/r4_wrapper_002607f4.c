/* GT PSP EBOOT 0x002607f4 - straight-line wrapper with 2 call(s). */
#include "r4_call.h"

void r4_tgt_002604fc(void *object, u8 value2, void *value3);
u32 r4_tgt_0028c480(void * a0, u32 a1, u32 a2, void * a3);

u32 r4_wrapper_002607f4(void * a0, u32 a1, u32 a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    r4_tgt_002604fc(a0, 0x14, gt_ptr_from_u32(a1));
    GT_STORE_P(((R4CallP0 *)(a0))->f_0 , r4_data_004cebb0);
    return r4_tgt_0028c480((u8 *)a0 + 0xc, a2, a2, a3);
}
