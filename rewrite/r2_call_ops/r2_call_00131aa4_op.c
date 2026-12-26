/* GT PSP EBOOT 0x00131aa4 - adapted operation */
#include "r2_call_ops.h"

s64 r2_call_00131aa4_op(void *arg, u32 arg_b)
{
  u32 outcome;
  s32 status;
  u64 outcome_b;
  outcome = r2_fn_b_001323fc();
  outcome_b = r2_fn_001324ac(outcome, arg_b, 0x26);
  status = ((s32)( ((((u64)( outcome_b))) >> 0x20)));
  if (((((s32)( outcome_b))) != (-1)) || ((outcome = 0, status != (-1))))
  {
    outcome = r2_fn_00131640(arg, 0xffffffff, ((s32)( outcome_b)), status);
  }
  return outcome;
}
