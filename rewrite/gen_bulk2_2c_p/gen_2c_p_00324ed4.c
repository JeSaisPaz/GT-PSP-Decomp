/* GT PSP EBOOT 0x00324ed4 - leaf helper */
#include "gen_bulk2_2c_p.h"

GenObj_2c_p_arg2_e0aa2e *gen_2c_p_00324ed4(float fvalue, float fvalue2, GenObj_2c_p_arg2_e0aa2e *value3)
{
  float fvalue3;
  fvalue3 = (float) gen_callee_00324e04(value3->f_8 - fvalue, fvalue2 - fvalue, 1);
  value3->f_8 = fvalue + fvalue3;
  return value3;
}
