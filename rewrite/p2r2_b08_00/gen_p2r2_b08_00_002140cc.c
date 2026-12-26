/* GT PSP EBOOT 0x002140cc - leaf helper */
#include "p2r2_b08_00.h"
void gen_p2r2_b08_00_002140cc(Arg0Object_515c82 *object, u32 value2)
{
  Frame_002140cc frame;
  float value_f;
  float ratio_f;
  s32 count;
  FUN_00213ebc(object, value2, &frame.slot_28, &frame.slot_24, &frame.slot_20, &frame.slot_1c);
  FUN_00214088(object, value2, &frame.slot_30, &frame.slot_2c);
  /* the four extents are integers; scale them down to the limits when their sum is over */
  value_f = gt_fpu_cvt_s_w(frame.slot_28 + frame.slot_24);
  if ((0.0f < value_f) && (frame.slot_30 < value_f))
  {
    ratio_f = GenDivF(frame.slot_30, value_f);
    frame.slot_24 = gt_fpu_trunc_w(GenMulF(ratio_f, gt_fpu_cvt_s_w(frame.slot_24)));
    frame.slot_28 = gt_fpu_trunc_w(GenMulF(ratio_f, gt_fpu_cvt_s_w(frame.slot_28)));
  }
  value_f = gt_fpu_cvt_s_w(frame.slot_20 + frame.slot_1c);
  if ((0.0f < value_f) && (frame.slot_2c < value_f))
  {
    ratio_f = GenDivF(frame.slot_2c, value_f);
    frame.slot_1c = gt_fpu_trunc_w(GenMulF(ratio_f, gt_fpu_cvt_s_w(frame.slot_1c)));
    frame.slot_20 = gt_fpu_trunc_w(GenMulF(ratio_f, gt_fpu_cvt_s_w(frame.slot_20)));
  }
  object->f32_8 = gt_fpu_cvt_s_w(frame.slot_28);
  object->f32_c = GenSubF(frame.slot_30, gt_fpu_cvt_s_w(frame.slot_24));
  object->f32_10 = gt_fpu_cvt_s_w(frame.slot_20);
  object->f32_14 = GenSubF(frame.slot_2c, gt_fpu_cvt_s_w(frame.slot_1c));
  FUN_00213c80(object, value2, &frame.slot_18, frame.slot_14);
  value_f = 0.0f;
  count = GT_LOAD_P(LocalView_p2r2_b08_00_NestedView_002140cc_1, object->ptr_0)->s32_c;
  if (0 < count)
  {
    value_f = GenDivF(GenSubF(frame.slot_30, frame.slot_18), gt_fpu_cvt_s_w(count));
  }
  object->f32_4 = value_f;
  return;
}
