/* GT PSP EBOOT 0x000a5488 - leaf helper */
#include "r2_rem_ops.h"

u32 r2_rem_000a5488_op(GenObj_rem_arg0_840626 *value)
{
  u32 result;
  if (GT_LOAD_P(void, value->f_10) == 0)
  {
    return 0;
  }
  result = gen_callee_000a20a8(GT_LOAD_P(void, value->f_10));
  return result;
}
