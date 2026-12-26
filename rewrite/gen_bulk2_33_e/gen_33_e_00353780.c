/* GT PSP EBOOT 0x00353780 - leaf helper */
#include "gen_bulk2_33_e.h"

void gen_33_e_00353780(u32 value, const float *color)
{
  u32 result;
  (void) value;
  result = gen_callee_00353e68(color);
  gen_callee2_00353714(gen_arru8_00568e00, result);
  return;
}
