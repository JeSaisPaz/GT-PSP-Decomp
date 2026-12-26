/* GT PSP EBOOT 0x00113758 - leaf helper */
#include "b04_course_02.h"
Arg0Object_76e874 *gen_b04_course_02_00113758(Arg0Object_76e874 *value, Arg1Object_8c46f4 *value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9)
{
  Frame_00113758 frame;
  LocalView_b04_course_02_00113758_ptr *object_ptr;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  object_ptr = GT_LOAD_P(LocalView_b04_course_02_00113758_ptr, value2->ptr_4);
  if (object_ptr == 0)
  {
    FUN_1eba_0034a648(value);
  }
  else
  {
    value_f = GT_LOAD_FN(Vcall_00113758_3, GT_LOAD_P(Vtable_00113758_ptr, object_ptr->ptr_0)->ptr_28)(object_ptr, value2, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9);
    scale_f = GT_LOAD_FN(Vcall_00113758_1, GT_LOAD_P(Vtable_00113758_obj1, ((LocalView_b04_course_02_00113758_obj1 *) GT_LOAD_P(LocalView_b04_course_02_00113758_ptr, value2->ptr_4))->ptr_0)->ptr_2c)(((LocalView_b04_course_02_00113758_obj1 *) GT_LOAD_P(LocalView_b04_course_02_00113758_ptr, value2->ptr_4)));
    ratio_f = GT_LOAD_FN(Vcall_00113758_1, GT_LOAD_P(Vtable_00113758_obj1, ((LocalView_b04_course_02_00113758_obj1 *) GT_LOAD_P(LocalView_b04_course_02_00113758_ptr, value2->ptr_4))->ptr_0)->ptr_34)(((LocalView_b04_course_02_00113758_obj1 *) GT_LOAD_P(LocalView_b04_course_02_00113758_ptr, value2->ptr_4)));
    factor_f = GT_LOAD_FN(Vcall_00113758_1_f, GT_LOAD_P(Vtable_00113758_obj1, ((LocalView_b04_course_02_00113758_obj1 *) GT_LOAD_P(LocalView_b04_course_02_00113758_ptr, value2->ptr_4))->ptr_0)->ptr_38)(((LocalView_b04_course_02_00113758_obj1 *) GT_LOAD_P(LocalView_b04_course_02_00113758_ptr, value2->ptr_4)));
    FUN_0034a360(value_f, scale_f, ratio_f, factor_f, value);
    GT_LOAD_FN(Vcall_00113758_2, GT_LOAD_P(Vtable_00113758_obj1, ((LocalView_b04_course_02_00113758_obj1 *) GT_LOAD_P(LocalView_b04_course_02_00113758_ptr, value2->ptr_4))->ptr_0)->ptr_30)(GT_LOAD_P(LocalView_b04_course_02_00113758_ptr, value2->ptr_4), &frame.slot_30);
    value->f32_24 = gt_fpu_from_bits(frame.slot_2c);
    value->f32_20 = GenBitsF32((u32) frame.slot_30);
  }
  return value;
}
