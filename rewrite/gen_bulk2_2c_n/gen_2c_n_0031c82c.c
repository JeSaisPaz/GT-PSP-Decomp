/* GT PSP EBOOT 0x0031c82c - leaf helper */
#include "gen_bulk2_2c_n.h"

u32 gen_2c_n_0031c82c(GenObj_2c_n_arg0_1014b4 *object)
{
  u8 result;
  result = 0;
  if (((s8) object->f_c) == '\0')
  {
    result = 1;
    if (object->f_4 < object->f_0)
    {
      result = gen_callee_0031c824(object, object->f_0 + (-1));
      result = result ^ 1;
    }
  }
  return (u8) (result);
}
