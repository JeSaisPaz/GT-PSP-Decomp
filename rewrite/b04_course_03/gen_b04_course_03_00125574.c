/* GT PSP EBOOT 0x00125574 - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_00125574(Arg0Object_7823ac *value, Arg1Object_c76783 *object2)
{
  LocalView_b04_course_03_00125574_tmp *object_ptr;
  float value_f;
  object_ptr = FUN_91c7_001237b4(GT_LOAD_P(LocalView_b04_course_03_00125574_tmp, value->ptr_8));
  value_f = object_ptr->f32_a4;
  if (0.0f < value_f)
  {
    object2->f32_0 = value_f;
    object2->f32_8 = value_f;
    object2->f32_4 = value_f;
  }
  else
  {
    object2->f32_0 = GT_LOAD_P(LocalView_b04_course_03_00125574_tmp, value->ptr_8)->f32_2108;
    object2->f32_4 = GT_LOAD_P(LocalView_b04_course_03_00125574_tmp, value->ptr_8)->f32_210c;
    object2->f32_8 = GT_LOAD_P(LocalView_b04_course_03_00125574_tmp, value->ptr_8)->f32_2110;
  }
  return;
}
