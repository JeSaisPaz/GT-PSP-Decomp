/* GT PSP EBOOT 0x00325034 - leaf helper */
#include "gen_bulk2_2c_p.h"

GenObj_2c_p_arg2_e0aa2e *gen_2c_p_00325034(float value, float value2, GenObj_2c_p_arg2_e0aa2e *value3)
{
  float fvalue;
  fvalue = gen_callee_00324fcc(value3->f_8, value, value2);
  value3->f_8 = fvalue;
  return value3;
}
