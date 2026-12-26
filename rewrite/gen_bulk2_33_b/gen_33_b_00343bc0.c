/* GT PSP EBOOT 0x00343bc0 - leaf helper */
#include "gen_bulk2_33_b.h"

u32 gen_33_b_00343bc0(u32 value, u32 *object2)
{
  u32 result;
  if (object2 != 0)
  {
    result = gen_callee2_00343bb4(gt_ptr_from_u32(value));
    *object2 = result;
  }
  return value;
}
