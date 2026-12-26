/* GT PSP EBOOT 0x00315390 - leaf helper */
#include "gen_bulk2_2c_l.h"

void gen_2c_l_00315390(u32 value, u32 value2, u32 value3)
{
  u32 result;
  (void) value2;
  result = gen_callee_0031535c(gt_ptr_from_u32(value), value2);
  gen_callee_00314bcc(value, result, value3);
  return;
}
