/* GT PSP EBOOT 0x001135f4 - leaf helper */
#include "b04_course_02.h"
float gen_b04_course_02_001135f4(Arg0Object_2878df *value, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  LocalView_b04_course_02_001135f4_ptr *object_ptr;
  u32 result;
  object_ptr = GT_LOAD_P(LocalView_b04_course_02_001135f4_ptr, value->ptr_4);
  if (object_ptr == 0)
  {
    return gt_fpu_from_bits(0x41000000);
  }
  result = gt_fpu_bits(GT_LOAD_FN(Vcall_001135f4_1, GT_LOAD_P(Vtable_001135f4_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), value4, value5, value6, fvalue7, fvalue8, fvalue9, fvalue10));
  return gt_fpu_from_bits(result);
}
