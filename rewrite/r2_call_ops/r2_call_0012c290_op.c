/* GT PSP EBOOT 0x0012c290 - adapted operation */
#include "r2_call_ops.h"

s32 r2_call_0012c290_op(u32 arg, u32 arg_b)
{
  u32 outcome;
  u64 outcome_b;
  outcome_b = r2_fn_0012c244(arg, arg_b);
  outcome = r2_fn_b_001323fc();
  return r2_fn_0013265c(outcome, ((u64) (u32) (((u32)( (outcome_b >> 0x20)))) << 32) | (u32) (((u32)( outcome_b))));
}
