/* GT PSP EBOOT 0x002cdd38 - leaf helper */
#include "gen_bulk2_2c_a.h"

u32 gen_2c_a_002cdd38(GenObj_2c_a_arg0_97195e *value, u32 value2, u32 value3)
{
  u32 result;
  result = 0;
  if (GT_LOAD_P(GenObj_2c_a_GenObjNest_002cdd38_1, value->f_78) != 0)
  {
    result = gen_callee_002d2600(GT_LOAD_P(GenObj_2c_a_GenObjNest_002cdd38_1, value->f_78)->f_29c, ((void *) value) + 0x44, value2, value3);
  }
  return result;
}
