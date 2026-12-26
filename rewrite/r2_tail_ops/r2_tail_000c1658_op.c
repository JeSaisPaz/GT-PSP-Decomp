/* GT PSP EBOOT 0x000c1658 - adapted operation */
#include "r2_tail_ops.h"

s32 r2_tail_000c1658_op(u32 arg, u32 arg_b, GenObj_t04_arg2_cd63f9 *ctx_c)
{
  u32 outcome;
  u32 outcome_b;
  outcome = r2_fn_000c147c(arg, arg_b);
  ctx_c->f_0 = outcome;
  outcome_b = r2_fn_000c1494(arg, arg_b);
  ctx_c->f_4 = outcome_b;
  return outcome_b;
}
