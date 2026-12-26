/* GT PSP EBOOT 0x00327d78 - leaf helper */
#include "gen_bulk2_2c_q.h"

void gen_2c_q_00327d78(GenObj_2c_q_arg0_c7f3b2 *value, u32 value2)
{
  gen_callee_00324dcc(gt_u32_from_ptr(value));
  value->f_2c = 0;
  value->f_30 = 0;
  gen_callee_00327918(value, value2);
  return;
}
