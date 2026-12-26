/* GT PSP EBOOT 0x000c5630 - leaf helper */
#include "r2_rem_ops.h"

void r2_rem_000c5630_op(GenObj_rem_GenObjNest_000c5630_1 *value, s32 value2)
{
  u32 result;
  value->f_18 = 0;
  if (value2 != 0)
  {
    value->f_18 = value2;
    result = gen_callee_002f2ea8(value2, gen_str_0049ca7c);
    value->f_1c = result;
    result = gen_callee_002f2ea8(value->f_18, gen_str_0049ca8c);
    value->f_20 = result;
    result = gen_callee_002f2ea8(value->f_18, gen_str_0049caa0);
    value->f_24 = result;
  }
  return;
}
