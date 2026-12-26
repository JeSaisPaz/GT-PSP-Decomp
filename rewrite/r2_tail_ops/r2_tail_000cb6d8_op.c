/* GT PSP EBOOT 0x000cb6d8 - record a speed sample into a sliding table */
#include "r2_tail_ops.h"
void r2_tail_000cb6d8_op(R2TailSpeedState *state)
{
  float ratio;
  s32 slot;
  float sample;
  float elapsed;
  float pending;
  ratio = gt_fpu_div(r2_ext_000caf88(state), state->ratio_13c);
  state->stored_e8 = state->ratio_13c;
  if (ratio < 0.05f)
    state->bucket_e0 = 0;
  else
    if (ratio < 0.1f)
    state->bucket_e0 = 1;
  else
    if (ratio < 0.15f)
    state->bucket_e0 = 2;
  else
    if (ratio < 0.2f)
    state->bucket_e0 = 3;
  else
    state->bucket_e0 = 4;
  slot = r2_ext_000cb6d0(state);
  sample = r2_ext_000caf98(state);
  elapsed = state->elapsed_d0;
  pending = state->pending_d4;
  state->samples_ec[slot] = sample;
  state->pending_d4 = 0.0f;
  state->elapsed_d0 = gt_fpu_add(elapsed, pending);
}

