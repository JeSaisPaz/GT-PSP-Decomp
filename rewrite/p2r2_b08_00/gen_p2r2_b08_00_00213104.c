/* GT PSP EBOOT 0x00213104 - leaf helper */
#include "p2r2_b08_00.h"
void gen_p2r2_b08_00_00213104(Arg0Object_dcc0bc *object, u32 value2)
{
  Frame_00213104 frame;
  float value_f;
  float scale_f;
  float ratio_f;
  FUN_7f4e_0016635c(value2, &frame.slot_4c, &frame.slot_48, 0, 0);
  FUN_001677ac(value2, &frame.slot_44, &frame.slot_40);
  FUN_420f_fix46d76a_00162b20(value2, &frame.slot_3c, &frame.slot_38, &frame.slot_34, &frame.slot_30);
  ratio_f = GenSubF(GenSubF(object->f32_4, object->f32_0), GenAddF(GenAddF(gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_3c)), frame.slot_44), gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_38))));
  scale_f = GenSubF(GenSubF(object->f32_c, object->f32_8), GenAddF(GenAddF(gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_34)), frame.slot_40), gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_30))));
  FUN_00163380(value2, &frame.slot_2c, frame.slot_28);
  FUN_0016326c(value2, &frame.slot_50, &frame.slot_4f);
  FUN_001632c8(value2, &frame.slot_4e, &frame.slot_4d);
  FUN_001630a0(value2);
  if (frame.slot_50 == '\0')
  {
    if (ratio_f <= 0.0f)
    {
      ratio_f = GenAddF(object->f32_0, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_3c)));
    }
    else
    {
      ratio_f = GenAddF(object->f32_0, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_3c)));
      if ((GenAddF(object->f32_0, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_3c))) <= frame.slot_4c) && ((value_f = GenSubF(GenSubF(object->f32_4, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_38))), frame.slot_44), ratio_f = frame.slot_4c, value_f < frame.slot_4c)))
      {
        ratio_f = value_f;
      }
    }
  }
  else
    if (frame.slot_4e == '\0')
  {
    ratio_f = GenAddF(GenAddF(object->f32_0, GenMulF(ratio_f, frame.slot_2c)), gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_3c)));
  }
  else
  {
    frame.slot_44 = GenSubF(GenSubF(object->f32_4, object->f32_0), gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_3c) + (s32) gt_fpu_bits(frame.slot_38)));
    ratio_f = GenAddF(object->f32_0, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_3c)));
  }
  frame.slot_4c = ratio_f;
  if (frame.slot_4f == '\0')
  {
    if (0.0f < scale_f)
    {
      if (GenAddF(object->f32_8, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_34))) <= frame.slot_48)
      {
        scale_f = GenSubF(GenSubF(object->f32_c, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_30))), frame.slot_40);
        if (scale_f < frame.slot_48)
        {
          frame.slot_48 = scale_f;
        }
        goto label_1;
      }
      frame.slot_48 = GenAddF(object->f32_8, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_34)));
    }
    else
    {
      frame.slot_48 = GenAddF(object->f32_8, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_34)));
    }
  }
  else
    if (frame.slot_4d == '\0')
  {
    frame.slot_48 = GenAddF(GenAddF(object->f32_8, GenMulF(scale_f, frame.slot_28[0])), gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_34)));
  }
  else
  {
    frame.slot_40 = GenSubF(GenSubF(object->f32_c, object->f32_8), gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_34) + (s32) gt_fpu_bits(frame.slot_30)));
    frame.slot_48 = GenAddF(object->f32_8, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_34)));
  }
  label_1:
  FUN_00213014(frame.slot_4c, frame.slot_48, frame.slot_44, frame.slot_40, object, value2);

  return;
}
