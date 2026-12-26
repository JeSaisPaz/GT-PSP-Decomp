/* GT PSP EBOOT 0x000d6b68 - adapted operation */
#include "r2_call_ops.h"

u64 r2_call_000d6b68_op(void *object1)
{
  u32 outcome;
  s32 status;
  u32 outcome_b;
  u64 outcome_c;
  u64 outcome_d;
  outcome_c = r2_fn_000d6af4(object1);
  outcome_b = ((u32)( (outcome_c >> 0x20)));
  outcome = ((u32)( outcome_c));
  status = r2_fn_0036ae4c(outcome, outcome_b, 0, 0);
  if (status < 1)
  {
    outcome_d = r2_fn_0036ae80((outcome & 1) | (((u32)( (outcome_c >> 1)))), ((s32)( ((outcome_c >> 1) >> 0x20))));
    outcome_b = ((u32)( ((((u64)( outcome_d))) >> 0x20)));
    outcome_d = r2_fn_0036d328(((s32)( outcome_d)), outcome_b, ((s32)( outcome_d)), outcome_b);
  }
  else
  {
    outcome_d = r2_fn_0036ae80(outcome, outcome_b);
  }
  outcome_d = r2_fn_0036d394(((s32)( outcome_d)), ((s32)( ((((u64)( outcome_d))) >> 0x20))), 0, 0x40080000);
  outcome_d = r2_fn_0036d720(((s32)( outcome_d)), ((s32)( ((((u64)( outcome_d))) >> 0x20))), 0, 0x40490000);
  return r2_fn_0036b1b8(((s32)( outcome_d)), ((s32)( ((((u64)( outcome_d))) >> 0x20))));
}
