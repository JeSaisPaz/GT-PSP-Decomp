/* GT PSP EBOOT 0x0020fb34 - straight-line wrapper with 3 call(s). */
#include "r4_call.h"

void r4_tgt_002c8b50(void *source, s32 input, void *source_object, void *target_object);
u32 r4_tgt_00330888(u32 a0, u32 a1, u32 a2, void * a3);
u32 r4_tgt_00330b24(u32 a0, u32 a1, u32 a2, void * a3);

u32 r4_wrapper_0020fb34(u32 a0, u32 a1, u32 a2, void * a3)
{
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    volatile u32 t1;
    t1 = r4_tgt_00330888(a0 + 0x10, a1, a2, a3);
    (void)t1;
    r4_tgt_002c8b50(gt_ptr_from_u32(a0 + 0x240), 0, gt_ptr_from_u32(a1), gt_ptr_from_u32(a2));
    return r4_tgt_00330b24(a0 + 0x10, a1, a2, a3);
}
