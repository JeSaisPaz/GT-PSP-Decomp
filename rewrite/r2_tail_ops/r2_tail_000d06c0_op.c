/* GT PSP EBOOT 0x000d06c0 - adapted operation */
#include "r2_tail_ops.h"

u32 r2_tail_000d06c0_op(GenObj_t10_arg0_c90172 *arg, u32 *ctx_b, u32 *ctx_c, s32 arg_d)
{
  s8 slot;
  u32 outcome;
  u32 outcome_b;
  if (arg_d == (-1))
  {
    slot = arg->f_7a + '\x01';
    arg_d = ((s32)( slot));
    arg->f_7a = slot;
    if (2 < arg_d)
    {
      arg_d = 0;
      arg->f_7a = 0;
    }
  }
  else
  {
    arg->f_7a = ((s8)( arg_d));
  }
  outcome = r2_fn_00305658((((void *)( arg))) + ((((s8)( arg_d))) * 0x28));
  *ctx_b = outcome;
  outcome_b = r2_fn_00305530((((void *)( arg))) + (arg->f_7a * 0x28));
  *ctx_c = outcome_b;
  return 1;
}
