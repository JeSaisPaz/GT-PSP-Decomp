/* GT PSP EBOOT 0x001baa78 - leaf helper */
#include "p2_b06_01.h"
void gen_p2_b06_01_001baa78(Arg0Object_17ffd2 *value, float *object2, float *object3, float *object4, float *object5)
{
  Frame_001baa78 frame;
  s32 result;
  LocalView_p2_b06_01_001baa78_ptr *object_ptr;
  float value_f;
  float scale_f;
  float ratio_f;
  object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001baa78_ptr, value->ptr_264);
  frame.slot_40 = 0;
  frame.slot_3c = 0;
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_004a1ea4);
  }
  GT_LOAD_FN(Vcall_001baa78_1, GT_LOAD_P(Vtable_001baa78_ptr, object_ptr->ptr_0)->ptr_74)(object_ptr, &frame.slot_40, &frame.slot_3c);
  FUN_b940_0016635c(value, 0, 0, &frame.slot_38, &frame.slot_34);
  ratio_f = gt_fpu_cvt_s_w((s32) gt_fpu_bits(value->f32_234));
  result = FUN_002157f0(((void *) value) + 0x22c);
  scale_f = gt_fpu_cvt_s_w(result);
  if ((frame.slot_40 == 0x780) && (0x437 < frame.slot_3c))
  {
    *object3 = 0.0f;
    *object2 = 0.0f;
    *object4 = ratio_f;
    *object5 = GenDivF(GenMulF(scale_f, 1088.0f), 1080.0f);
  }
  else
  {
    value_f = GenDivF(frame.slot_34, scale_f);
    if (GenDivF(frame.slot_38, ratio_f) <= GenDivF(frame.slot_34, scale_f))
    {
      value_f = GenDivF(frame.slot_38, ratio_f);
    }
    *object4 = GenMulF(value_f, ratio_f);
    *object5 = GenMulF(value_f, scale_f);
    *object2 = GenMulF(GenSubF(frame.slot_38, *object4), 0.5f);
    *object3 = GenMulF(GenSubF(frame.slot_34, *object5), 0.5f);
  }
  return;
}
