/* GT PSP EBOOT 0x000c3844 - leaf helper */
#include "r2_rem_ops.h"

void r2_rem_000c3844_op(GenObj_rem_arg0_6b23b0 *object, s32 value2)
{
  s32 result;
  object->f_0 = 0;
  if (value2 != 0)
  {
    object->f_0 = value2;
    result = gen_callee_002f2ea8(value2, gen_str_0049ca60);
    object->f_c = result;
    result = gen_callee_002f2ea8(object->f_0, gen_str_0049ca70);
    object->f_10 = result;
  }
  return;
}
