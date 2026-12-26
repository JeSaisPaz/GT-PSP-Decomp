/* GT PSP EBOOT 0x0031c8f0 - leaf helper */
#include "gen_bulk2_2c_n.h"

s32 gen_2c_n_0031c8f0(GenObj_2c_n_arg0_cd63f9 *object, u32 value2)
{
  u32 result;
  object->f_0 = value2;
  result = gen_callee_0031c8c8(value2);
  object->f_4 = result;
  return result;
}
