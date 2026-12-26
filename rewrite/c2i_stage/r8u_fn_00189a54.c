/* GT PSP EBOOT 0x00189a54 - translated from EBOOT decompilation */
#include "c2r3_rest.h"

extern u32 r8u_call_001795d0(void * p0, u32 p1, void * p2);

u32 r8u_fn_00189a54(s32 value, u32 value2, u32 value3)
{
    s32 tmp = 0;

    tmp = r8u_call_001795d0(gt_ptr_from_u32((u32)value + 0x38), value2, gt_ptr_from_u32(value3));
    if ((tmp == 0) && (tmp = r8u_call_001795d0(gt_ptr_from_u32((u32)value + 0x130),value2,gt_ptr_from_u32(value3)), tmp == 0)) {
        return 0;
    }
    return 1;
}