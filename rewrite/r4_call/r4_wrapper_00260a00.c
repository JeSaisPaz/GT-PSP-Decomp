/* GT PSP EBOOT 0x00260a00 - straight-line wrapper with 2 call(s). */
#include "r4_call.h"

u32 r4_tail2_0028c480(void *a0, u32 a1);

void r4_tgt_002604fc(void * a0, u32 a1, u32 a2, void * a3);

u32 r4_wrapper_00260a00(void * a0, u32 a1, u32 a2, void * a3)
{
    u32 value;
    (void)r4_tgt_002604fc(a0, 10, a1, a3);
    GT_STORE_P(((R4CallP0 *)(a0))->f_0 , r4_data_004cea20);
    value = r4_tail2_0028c480((u8 *)a0 + 0x0000000cu, a2);
    return value;
}
