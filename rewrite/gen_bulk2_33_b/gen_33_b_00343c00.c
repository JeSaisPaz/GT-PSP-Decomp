/* GT PSP EBOOT 0x00343c00 - leaf helper */
#include "gen_bulk2_33_b.h"

u32 gen_33_b_00343c00(s16 *object, u32 value2, u32 value3)
{
  (void) value2;
  if (0x1b < value3)
  {
    gen_callee2_00375a88(object, gt_ptr_from_u32(value2), value3);
    *object = ((s16) value3) + (-0x1c);
  }
  return (u8) (0x1b < value3);
}
