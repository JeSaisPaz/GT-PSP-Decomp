/* GT PSP EBOOT 0x00385124 - leaf helper */
#include "gen_bulk2_33_o.h"

void *gen_33_o_00385124(void *value, u32 value2, void *value3)
{
  (void) value2;
  gen_callee_00384f44(value, gt_ptr_from_u32(value2));
  gen_callee_00385054(value, value3);
  return value;
}
