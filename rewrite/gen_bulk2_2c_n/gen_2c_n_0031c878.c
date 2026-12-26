/* GT PSP EBOOT 0x0031c878 - leaf helper */
#include "gen_bulk2_2c_n.h"

u32 gen_2c_n_0031c878(GenObj_2c_n_arg0_0a383f *object)
{
  u8 result;
  result = 0;
  if (((s8) object->f_c) == '\0')
  {
    result = 1;
    if ((object->f_0 + 1) < object->f_8)
    {
      result = gen_callee_0031c824(object, object->f_0 + 1);
      result = result ^ 1;
    }
  }
  return (u8) (result);
}
