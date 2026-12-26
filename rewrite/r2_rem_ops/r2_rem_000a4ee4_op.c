/* GT PSP EBOOT 0x000a4ee4 - leaf helper */
#include "r2_rem_ops.h"

u32 r2_rem_000a4ee4_op(GenObj_rem_arg0_402260 *value)
{
  float fvalue;
  if (GT_LOAD_P(void, value->f_c) == 0)
  {
    return 0;
  }
  fvalue = gen_callee_001518c8(GT_LOAD_P(void, value->f_c), 0);
  return fvalue;
}
