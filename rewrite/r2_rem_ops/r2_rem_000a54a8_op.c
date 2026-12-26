/* GT PSP EBOOT 0x000a54a8 - leaf helper */
#include "r2_rem_ops.h"

u32 r2_rem_000a54a8_op(GenObj_rem_arg0_840626 *value)
{
  u32 result;
  if (GT_LOAD_P(void, value->f_10) == 0)
  {
    return 0;
  }
  result = gen_callee_000a20c8(GT_LOAD_P(void, value->f_10));
  return result;
}
