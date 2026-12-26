/* GT PSP EBOOT 0x00122488 - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_00122488(Arg0Object_d3dbde *object, Arg1Object_d0ad12 *object2, u32 value3_word, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9)
{
  (void) fvalue7;
  u8 value3 = (u8) value3_word;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  value_f = object2->f32_4;
  ratio_f = object2->f32_8;
  object->f32_14 = object2->f32_0;
  object->f32_18 = value_f;
  object->f32_1c = ratio_f;
  scale_f = GenMulF((float) object2->f32_c, gen_fdata_004d9d68);
  object->f32_24 = object2->f32_10;
  factor_f = object2->f32_14;
  object->f32_20 = scale_f;
  object->f32_28 = factor_f;
  if (value3 == '\0')
  {
    return;
  }
  GT_LOAD_FN(Vcall_00122488_1, GT_LOAD_P(Vtable_00122488_object, object->ptr_0)->ptr_10)(object, 0.0f, object2, 0, gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue8, fvalue9);
  return;
}
