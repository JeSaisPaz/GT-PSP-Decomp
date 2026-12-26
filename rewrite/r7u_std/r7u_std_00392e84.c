/* GT PSP EBOOT 0x00392e84 - leaf helper */
#include "r7u_std.h"

void *r7u_std_00392e84(u32 value, s32 value2)
{
  return gt_ptr_from_u32(r7u_callee_0006e484(value, value2 + (-0xc)));
}
