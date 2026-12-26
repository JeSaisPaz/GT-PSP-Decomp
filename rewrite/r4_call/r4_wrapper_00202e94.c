/* GT PSP EBOOT 0x00202e94 - straight-line wrapper with 1 call(s). */
#include "r4_call.h"

u32 r4_tgt_001f5b54(void *a0, u32 a1);

void *r4_wrapper_00202e94(void *a0, u32 a1)
{
    return gt_ptr_from_u32(r4_tgt_001f5b54((void *)((u8 *)a0 + 0x10c), a1));
}
