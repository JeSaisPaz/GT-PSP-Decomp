/* GT PSP EBOOT 0x0011c7d4 - leaf helper */
#include "b04_course_02.h"
void gen_b04_course_02_0011c7d4(Arg0Object_cf51ad *object, void *value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7)
{
  float value_f;
  value_f = (float) GT_LOAD_FN(Vcall_0011c7d4_1, GT_LOAD_P(Vtable_0011c7d4_object, object->ptr_0)->ptr_14)(object, value2, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7);
  if (((u8) GT_LOAD_P(LocalView_b04_course_02_NestedView_0011c7d4_1, object->ptr_8)->s8_24c) == '\0')
  {
    value_f = GenAddF((float) object->f32_c, GenMulF(GenSubF(value_f, (float) object->f32_c), GenMulF(gen_fdata_004d9d68, 12.0f)));
    object->f32_c = value_f;
    FUN_3dfe_0034b3b0(value_f, value2);
    return;
  }
  return;
}
