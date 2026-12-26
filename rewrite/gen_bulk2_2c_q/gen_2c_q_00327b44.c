/* GT PSP EBOOT 0x00327b44 - leaf helper */
#include "gen_bulk2_2c_q.h"

void gen_2c_q_00327b44(GenObj_2c_q_arg0_74b67a *value)
{
  if (value->f_40 == 0)
  {
    return;
  }
  value->f_40_u32 = 0;
  gen_callee_003763bc(GT_LOAD_P(void, value->f_44), value->f_48, 8, gen_code_003278d0);
  return;
}
