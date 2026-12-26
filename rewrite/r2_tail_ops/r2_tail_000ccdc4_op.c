/* GT PSP EBOOT 0x000ccdc4 - accumulate tire-stint timing stamps when enabled */
#include "r2_tail_ops.h"
void r2_tail_000ccdc4_op(R2TailTireGrip *grip, u32 unused, u8 *track, s8 *enabled, u32 context)
{
  s32 i;
  float lower;
  float upper;
  (void) unused;
  if ((*enabled) == 0)
    return;
  upper = gt_fpu_add(gt_fpu_mul(gt_fpu_cvt_s_w(grip->target_1c), r2_ext_000f7028(context)), grip->offset_20);
  lower = gt_fpu_add(gt_fpu_mul(gt_fpu_cvt_s_w(grip->value_18), r2_ext_000f7028(context)), grip->base_0);
  if (lower < upper)
    return;
  for (i = 0; i < 4; i++)
  {
    s32 value = r2_ext_000d2218(track + 4, i);
    float scaled;
    if (gt_fpu_cvt_s_w(value) < 0.0f)
      continue;
    scaled = r2_ext_000f70c8(gt_fpu_cvt_s_w(value), context);
    if (r2_ext_000f7144(scaled, grip->limit_4, grip->base_0, context) <= 0)
      continue;
    if (grip->stamp_184[i] != 0x481907ffu)
      continue;
    grip->flag_5a = 1;
    grip->stamp_184[i] = r2_ext_000ccc80(r2_ext_000f717c(scaled, grip->limit_4, grip->base_0, context), grip, enabled);
  }

}

