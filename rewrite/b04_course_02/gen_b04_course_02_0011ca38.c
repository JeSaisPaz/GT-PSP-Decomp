/* GT PSP EBOOT 0x0011ca38 - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_0011ca38(Arg0Object_cc9ccd *value, void *value2)
{
  LocalView_b04_course_02_0011ca38_ptr *object_ptr;
  s32 state;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  s32 status;
  factor_f = GenBitsF32((u32) 0x3fc90fdb);
  object_ptr = FUN_001220ec(GT_LOAD_P(LocalView_b04_course_02_0011ca38_ptr, value->ptr_8));
  state = GT_LOAD_FN(Vcall_0011ca38_1, GT_LOAD_P(Vtable_0011ca38_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr, 8);
  if (state == 0)
  {
    factor_f = GenBitsF32((u32) 0);
  }
  status = GT_LOAD_FN(Vcall_0011ca38_1, GT_LOAD_P(Vtable_0011ca38_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr, 0x10);
  if (status != 0)
  {
    factor_f = GenBitsF32((u32) 0xbfc90fdb);
  }
  value_f = GT_LOAD_FN(Vcall_0011ca38_2_f, GT_LOAD_P(Vtable_0011ca38_ptr, object_ptr->ptr_0)->ptr_10)(object_ptr);
  scale_f = GT_LOAD_FN(Vcall_0011ca38_2, GT_LOAD_P(Vtable_0011ca38_ptr, object_ptr->ptr_0)->ptr_14)(object_ptr);
  ratio_f = (float) FUN_0011c2a0(value_f, GenBitsF32((u32) 0xbfc8ef16), factor_f, scale_f);
  if (ratio_f != 0.0f)
  {
    GT_LOAD_P(LocalView_b04_course_02_0011ca38_ptr, value->ptr_8)->u8_24d = 1;
  }
  if (GenAbsF(ratio_f) < 1.5707964f)
  {
    if (ratio_f == 0.0f)
    {
      value->f32_c = ratio_f;
    }
    else
    {
      ratio_f = GenAddF(value->f32_c, GenMulF(GenSubF(ratio_f, value->f32_c), GenMulF(gen_fdata_004d9d68, 12.0f)));
      value->f32_c = ratio_f;
    }
  }
  else
  {
    value->f32_c = ratio_f;
  }
  if (((u8) GT_LOAD_P(LocalView_b04_course_02_0011ca38_ptr, value->ptr_8)->s8_24c) != '\0')
  {
    ratio_f = GenNegF(ratio_f);
  }
  FUN_3dfe_0034b3b0(ratio_f, value2);
  return;
}
