/* GT PSP EBOOT 0x0012cc0c - adapted operation */
#include "r2_call_ops.h"

u32 r2_call_0012cc0c_op(u32 arg, u32 arg_b)
{
  u32 outcome;
  s64 status;
  outcome = r2_fn_b_001323fc();
  status = r2_fn_001324ac(outcome, arg, 0);
  if (status == (-1))
  {
    outcome = r2_fn_a_001323fc(0xffffffff, 0xffffffff);
    status = r2_fn_001324ac(outcome, arg, 0x26);
    if (status == (-1))
    {
      return 0;
    }
  }
  outcome = r2_fn_0012cb60(((s32)( status)), ((s32)( ((((u64)( status))) >> 0x20))), arg_b);
  __asm__ __volatile__("" : "+r" (outcome));
  return outcome;
}
