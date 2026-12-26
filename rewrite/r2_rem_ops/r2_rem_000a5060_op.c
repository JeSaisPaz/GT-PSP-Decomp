/* GT PSP EBOOT 0x000a5060 - leaf helper */
#include "r2_rem_ops.h"

float r2_rem_000a5060_op(GenObj_rem_arg0_c61586 *value, u32 value2)
{
  float fvalue;
  if (GT_LOAD_P(void, value->f_c) == 0)
  {
    return 0.0f;
  }
  fvalue = gen_callee_00153930(GT_LOAD_P(void, value->f_c), value2);
  return fvalue;
}
