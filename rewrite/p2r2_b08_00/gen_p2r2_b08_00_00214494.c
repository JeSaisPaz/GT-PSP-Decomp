/* GT PSP EBOOT 0x00214494 - leaf helper */
#include "p2r2_b08_00.h"
void gen_p2r2_b08_00_00214494(Arg0Object_ef2a5e *object, u32 value2)
{
  Frame_00214494 frame;
  s32 state;
  float value_f;
  float scale_f;
  FUN_0021404c(object, value2, &frame.slot_4c, &frame.slot_48);
  FUN_00213cac(object, value2, &frame.slot_44, &frame.slot_40);
  FUN_00213cd8(object, value2, &frame.slot_3c, &frame.slot_38, &frame.slot_34, &frame.slot_30);
  FUN_00213d24(object, value2, &frame.slot_2c, frame.slot_28);
  FUN_00213d50(object, value2, &frame.slot_50, &frame.slot_4f);
  FUN_00213e90(object, value2, &frame.slot_4e, &frame.slot_4d);
  value_f = GenAddF(gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_34) + (s32) gt_fpu_bits(frame.slot_30)), frame.slot_40);
  scale_f = GenAddF(gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_3c) + (s32) frame.slot_38), frame.slot_44);
  if (GT_LOAD_P(LocalView_p2r2_b08_00_NestedView_00214494_1, object->ptr_0)->s8_4 != '\0')
  {
    scale_f = GT_LOAD_P(LocalView_p2r2_b08_00_NestedView_00214494_1, object->ptr_0)->f32_10;
    frame.slot_44 = GenSubF(scale_f, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_3c) + (s32) frame.slot_38));
  }
  if (frame.slot_50 != '\0')
  {
    scale_f = GenAddF(scale_f, (float) object->f32_4);
  }
  state = FUN_00213b38(object, value2);
  if (state == 2)
  {
    frame.slot_4c = GenAddF(GenSubF((float) object->f32_c, scale_f), gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_3c)));
    object->f32_c = GenSubF((float) object->f32_c, GenAddF(scale_f, gt_fpu_cvt_s_w(GT_LOAD_P(LocalView_p2r2_b08_00_NestedView_00214494_1, object->ptr_0)->s32_8)));
  }
  else
  {
    frame.slot_4c = GenAddF((float) object->f32_8, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_3c)));
    object->f32_8 = GenAddF((float) object->f32_8, GenAddF(scale_f, gt_fpu_cvt_s_w(GT_LOAD_P(LocalView_p2r2_b08_00_NestedView_00214494_1, object->ptr_0)->s32_8)));
  }
  if (frame.slot_50 != '\0')
  {
    if (frame.slot_4e == '\0')
    {
      frame.slot_4c = GenAddF(GenMulF((float) object->f32_4, frame.slot_2c), frame.slot_4c);
    }
    else
    {
      frame.slot_44 = GenAddF((float) object->f32_4, frame.slot_44);
    }
  }
  if (frame.slot_4f == '\0')
  {
    scale_f = (float) object->f32_10;
    if (0.0f < GenSubF(GenSubF((float) object->f32_14, scale_f), value_f))
    {
      if (GenAddF(scale_f, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_34))) <= frame.slot_48)
      {
        value_f = GenSubF(GenSubF((float) object->f32_14, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_30))), frame.slot_40);
        if (value_f < frame.slot_48)
        {
          frame.slot_48 = value_f;
        }
        goto label_1;
      }
      frame.slot_48 = GenAddF(scale_f, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_34)));
    }
    else
    {
      frame.slot_48 = GenAddF(scale_f, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_34)));
    }
  }
  else
  {
    frame.slot_48 = (float) object->f32_10;
    value_f = GenSubF(GenSubF((float) object->f32_14, frame.slot_48), value_f);
    if (frame.slot_4d == '\0')
    {
      frame.slot_48 = GenAddF(GenAddF(frame.slot_48, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_34))), GenMulF(value_f, frame.slot_28[0]));
    }
    else
    {
      frame.slot_40 = GenAddF(value_f, frame.slot_40);
      frame.slot_48 = GenAddF(frame.slot_48, gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_34)));
    }
  }
  label_1:
  FUN_0021445c(frame.slot_4c, frame.slot_48, frame.slot_44, frame.slot_40, object, value2);

  return;
}
