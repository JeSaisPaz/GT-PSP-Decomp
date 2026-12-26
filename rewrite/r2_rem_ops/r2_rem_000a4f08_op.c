/* GT PSP EBOOT 0x000a4f08 - leaf helper */
#include "r2_rem_ops.h"

float r2_rem_000a4f08_op(GenObj_rem_arg0_402260 *value)
{
  float fvalue;
  if (GT_LOAD_P(void, value->f_c) == 0)
  {
    return 0.0f;
  }
  fvalue = gen_callee_001519d0(GT_LOAD_P(void, value->f_c), 0.0f);
  return fvalue;
}
