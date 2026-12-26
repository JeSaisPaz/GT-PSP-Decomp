/* GT PSP EBOOT 0x000ccb0c - update a steering/tire angle state machine */
#include "r2_tail_ops.h"
void r2_tail_000ccb0c_op(R2TailTireState *state, u32 arg, u32 context)
{
  float out[2];
  s32 count;
  r2_ext_000f6c80(out, gt_ptr_from_u32(context), gt_ptr_from_u32(arg), state->value_0);
  if (out[1] < 0.0f)
    return;
  state->value_0 = out[1];
  count = r2_ext_000f7144(r2_ext_000f7000(context), state->limit_4, state->value_0, context);
  if (count < 1)
  {
    if (count == 0)
      goto check;
  }
  else
    if (state->limit_4 < gt_fpu_sub(r2_ext_000f7028(context), 10.0f))
  {
    goto check;
  }
  state->total_18 += count;
  state->result_28 = r2_ext_000f717c(r2_ext_000f7000(context), state->limit_4, state->value_0, context);
  if (state->count_14 < state->total_18)
  {
    if (state->flag_27 == 0)
    {
      state->count_14 = state->total_18;
      state->flag_24 = 1;
      state->threshold_c = 0.0f;
    }
    else
      state->threshold_c = 0.0f;
  }
  check:
  if (((state->threshold_c < state->value_0) && (r2_ext_000f7100(state->value_0, state->limit_4, context, 0) > 0.0f)) && (state->count_14 == state->total_18))
    state->threshold_c = state->value_0;

}

