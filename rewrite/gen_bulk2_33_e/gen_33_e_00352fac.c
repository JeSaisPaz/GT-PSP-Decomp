/* GT PSP EBOOT 0x00352fac - leaf helper */
#include "gen_bulk2_33_e.h"

void *gen_33_e_00352fac(u32 value, u32 value2, s8 value3)
{
  (void) value;
  (void) value2;
  if (value3 == '\0')
  {
    return gt_ptr_from_u32(gen_callee2_00352e20(gt_ptr_from_u32(value), value2));
  }
  return gt_ptr_from_u32(gen_callee_00352ec0(gt_ptr_from_u32(value), value2));
}
