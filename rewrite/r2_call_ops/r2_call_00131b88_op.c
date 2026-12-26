/* GT PSP EBOOT 0x00131b88 - adapted operation */
#include "r2_call_ops.h"

u32 r2_call_00131b88_op(u32 arg, u32 arg_b)
{
  u32 outcome;
  s64 status;
  outcome = r2_fn_b_001323fc();
  status = r2_fn_001324ac(outcome, arg_b, 0);
  if (status == (-1))
  {
    outcome = r2_fn_001323fc(arg);
    status = r2_fn_001324ac(outcome, arg_b, 0x26);
    if (status == (-1))
    {
      return 0;
    }
  }
  outcome = r2_fn_00131b10(arg, 0, (u32) status, (u32) (((u64) status) >> 32));
  return outcome;
}
