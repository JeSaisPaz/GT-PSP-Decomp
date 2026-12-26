/* GT PSP EBOOT 0x000f25e4 - adapted operation */
#include "r2_call_ops.h"

void r2_call_000f25e4_op(R2AngleState *status, float value_18, float value_20)
{
  u64 outcome;
  u64 outcome_b;
  u64 outcome_c;
  float angle;
  status->value_18 = value_18;
  status->value_20 = value_20;
  outcome = r2_fn_0036cf28(value_20);
  outcome_b = r2_fn_0036d394(((u32)( outcome)), ((u32)( (outcome >> 0x20))), 0x54442d18u, 0x400921fbu);
  outcome_c = r2_fn_0036d720(((u32)( outcome_b)), ((u32)( (outcome_b >> 0x20))), 0u, 0x40668000u);
  angle = r2_fn_0036dec8(((u32)( outcome_c)), ((u32)( (outcome_c >> 0x20))));
  status->value_24 = r2_fn_003622c4(angle);
  status->value_28 = r2_fn_00362524(angle);
  return;
}
