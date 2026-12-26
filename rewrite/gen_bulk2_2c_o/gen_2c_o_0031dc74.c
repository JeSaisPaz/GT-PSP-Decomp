/* GT PSP EBOOT 0x0031dc74 - leaf helper */
#include "gen_bulk2_2c_o.h"

void gen_2c_o_0031dc74(GenObj_2c_o_arg0_39a4ed *value)
{
  u32 result;
  GT_STORE_P(value->f_f0 , ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) value))))))))))))) + 4);
  result = gen_callee_0031dc64(value);
  value->f_f4 = result;
  return;
}
