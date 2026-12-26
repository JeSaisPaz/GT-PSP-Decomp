/* GT PSP EBOOT 0x000a4ec0 - leaf helper */
#include "r2_rem_ops.h"

u32 r2_rem_000a4ec0_op(GenObj_rem_arg0_840626 *value)
{
  u32 result;
  if (GT_LOAD_P(void, value->f_10) == 0)
  {
    return 0xffffffff;
  }
  result = (u32) gen_callee_000a1ee0(GT_LOAD_P(void, value->f_10));
  return result;
}
