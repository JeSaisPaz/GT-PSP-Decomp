/* GT PSP EBOOT 0x0033bf44 - leaf helper */
#include "gen_bulk2_2c_u_nt.h"

void gen_2c_u_nt_0033bf44(u32 value, u32 value2, u16 value3)
{
  (void) value2;
  gen_callee_0033b838(gt_ptr_from_u32(value));
  gen_callee_0033ba3c(value, value3);
  gen_callee_0033b7a8(value, 2);
  return;
}
