/* GT PSP EBOOT 0x0012bfe0 - adapted operation */
#include "r2_call_ops.h"

u32 r2_call_0012bfe0_op(s32 arg, s32 arg_b, u8 *ctx_c, u32 arg_d)
{
  u32 outcome;
  void *ref;
  *ctx_c = 0;
  if ((arg != (-1)) || ((outcome = 0, arg_b != (-1))))
  {
    outcome = r2_fn_b_001323fc();
    ref = r2_fn_001325f8(outcome, ((u64) (u32) (arg_b) << 32) | (u32) (arg));
    if (ref == 0)
    {
      outcome = 0;
    }
    else
    {
      r2_fn_00378830(ctx_c, ref, arg_d);
      outcome = 1;
    }
  }
  return outcome;
}
