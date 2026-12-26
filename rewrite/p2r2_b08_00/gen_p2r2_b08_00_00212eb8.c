/* GT PSP EBOOT 0x00212eb8 - leaf helper */
#include "p2r2_b08_00.h"
void gen_p2r2_b08_00_00212eb8(Arg0Object_dcc0bc *object, u32 value2)
{
  Frame_00212eb8 frame;
  float value_f;
  float scale_f;
  FUN_420f_fix735b66_00209048(value2, &frame.slot_28, &frame.slot_24, &frame.slot_20, frame.slot_1c);
  FUN_02e9_0016635c(value2, 0, 0, &frame.slot_30, &frame.slot_2c);
  value_f = (float) (frame.slot_28 + frame.slot_24);
  if (0.0f < value_f)
  {
    if (frame.slot_30 < value_f)
    {
      frame.slot_24 = gt_fpu_trunc_w(GenMulF(GenDivF(frame.slot_30, value_f), (float) frame.slot_24));
      frame.slot_28 = gt_fpu_trunc_w(GenMulF(GenDivF(frame.slot_30, value_f), (float) frame.slot_28));
    }
  }
  scale_f = (float) (frame.slot_20 + frame.slot_1c[0]);
  if (0.0f < scale_f)
  {
    if (frame.slot_2c < scale_f)
    {
      frame.slot_1c[0] = gt_fpu_trunc_w(GenMulF(GenDivF(frame.slot_2c, scale_f), gt_fpu_cvt_s_w(frame.slot_1c[0])));
      frame.slot_20 = gt_fpu_trunc_w(GenMulF(GenDivF(frame.slot_2c, scale_f), (float) frame.slot_20));
    }
  }
  object->f32_0 = (float) frame.slot_28;
  object->f32_c = GenSubF(frame.slot_2c, gt_fpu_cvt_s_w(frame.slot_1c[0]));
  object->f32_4 = GenSubF(frame.slot_30, (float) frame.slot_24);
  object->f32_8 = (float) frame.slot_20;
  return;
}
