/* GT PSP EBOOT 0x000cfe98 - compute a penalty angle from the active course record */
#include "r2_tail_ops.h"
R2TailAngleResult *r2_tail_000cfe98_op(R2TailAngleResult *out, R2TailContextHolder *holder, s32 delta, s32 offset)
{
  R2TailCallContext *context = GT_LOAD_P(R2TailCallContext, holder->context);
  u8 *entry;
  u32 state;
  u8 code;
  float penalty;
  float per_unit;
  float angle;
  float converted;
  r2_ext_000cef9c(out);
  if (offset >= 0)
    delta -= offset;
  state = context->state_61c;
  entry = r2_ext_000ceb34(holder);
  penalty = -400.0f;
  if (entry != 0)
  {
    if ((r2_ext_000d22fc(&context->field_4) == 1) || (r2_ext_000d22fc(&GT_LOAD_P(R2TailCallContext, holder->context)->field_4) == 2))
    {
      code = entry[0x19];
      per_unit = 0.0f;
    }
    else
    {
      code = entry[0x23];
      per_unit = (float) entry[0x25];
    }
    penalty = gt_fpu_cvt_s_w((s32) (((u32) code) * (-10)));
    if (penalty == 0.0f)
      penalty = -400.0f;
    if (per_unit == 0.0f)
      per_unit = 20.0f;
  }
  else
  {
    per_unit = 20.0f;
  }
  angle = gt_fpu_sub(penalty, gt_fpu_mul(per_unit, gt_fpu_cvt_s_w(delta)));
  out->angle_18 = angle;
  converted = r2_ext_000cebc8(angle, state);
  r2_ext_000cf90c(converted, 0.0f, state, out->out_a, out->out_b, 6);
  out->value_1c = r2_ext_000cf0b0(holder);
  out->flag_20 = 1;
  return out;
}

