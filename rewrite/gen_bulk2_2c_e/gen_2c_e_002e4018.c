/* GT PSP EBOOT 0x002e4018 - leaf helper */
#include "gen_bulk2_2c_e.h"

void gen_2c_e_002e4018(u32 value, GenObj_2c_e_arg1_31e67e *object2)
{
  u32 result;
  result = 0x18;
  if (object2->f_0 == 9)
  {
    result = 0;
  }
  gen_callee_002e353c(value, object2->f_4, result);
  return;
}
