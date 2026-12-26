/* GT PSP EBOOT 0x00124880 - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_00124880(Arg0Object_f46eab *value, Arg1Object_fe53a5 *value2)
{
  LocalView_b04_course_03_00124880_ptr *object_ptr;
  u32 result;
  u32 call_result;
  u32 out_value;
  float value_f;
  float scale_f;
  u32 status_value;
  object_ptr = FUN_91c7_001237b4(value);
  FUN_6c6e_00122ab8(object_ptr, ((void *) value2) + 0x5c);
  result = FUN_0012395c(value);
  value2->u32_6c = result;
  value2->u32_70 = value->u32_1fb0;
  call_result = GT_LOAD_FN(Vcall_00124880_1, GT_LOAD_P(Vtable_00124880_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
  value2->u32_74 = call_result;
  out_value = FUN_001239e0(value);
  value2->u32_78 = out_value;
  value_f = FUN_001240f4(value);
  value2->f32_7c = value_f;
  scale_f = FUN_00124794(value);
  value2->f32_80 = scale_f;
  status_value = FUN_00123904(value);
  value2->u32_84 = status_value;
  return;
}
