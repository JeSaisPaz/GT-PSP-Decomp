/* GT PSP EBOOT 0x000caf98 - return a normalized time sample based on a level */
#include "r2_tail_ops.h"
float r2_tail_000caf98_op(R2TailSpeedState *state)
{
  float reference;
  float value;
  reference = (state->state_12c < 2) ? (state->ratio_13c) : (state->stored_e8);
  value = r2_ext_000caf88(state);
  return gt_fpu_div(gt_fpu_div(value, reference), 0.2f);
}

