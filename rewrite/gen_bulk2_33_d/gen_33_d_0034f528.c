/* GT PSP EBOOT 0x0034f528 - leaf helper */
#include "gen_bulk2_33_d.h"

void gen_33_d_0034f528(GenObj_33_d_arg0_26ab4f *object, u32 value2, u32 value3, u32 value4, u32 value5)
{
  u32 result;
  result = gen_callee_0034f210(object->f_0, value2, value3, value4, value5);
  object->f_0 = result;
  gen_callee_0044fcdc(value2, ((void *) object) + 4);
  gen_callee_0034f258(object, 0, 0, 0, 0, 0);
  object->f_10 = 0;
  return;
}
