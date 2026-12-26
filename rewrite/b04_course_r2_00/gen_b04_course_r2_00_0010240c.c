/* GT PSP EBOOT 0x0010240c - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_0010240c(Arg0Object_1dabba *object, Arg1Object_9aac6c *value2)
{
  LocalView_b04_course_r2_00_0010240c_tmp *object_ptr;
  float value_f;
  s32 state;
  state = FUN_00102398(object);
  if (state == 0)
  {
    return;
  }
  object_ptr = GT_LOAD_P(LocalView_b04_course_r2_00_0010240c_tmp, object->ptr_0);
  value_f = value2->f32_1c;
  if (0.0f < object_ptr->f32_154)
  {
    FUN_00102038(GT_LOAD_P(LocalView_b04_course_r2_00_NestedView_0010240c_1, object_ptr->ptr_14)->u32_48, *((float *) (((u8 *) gt_ptr_from_u32(*((u32 *) (((u8 *) object) + 0x0)))) + 0x154)));
    object_ptr = GT_LOAD_P(LocalView_b04_course_r2_00_0010240c_tmp, object->ptr_0);
  }
  FUN_001021f4(value_f, GT_LOAD_P(LocalView_b04_course_r2_00_NestedView_0010240c_1, object_ptr->ptr_14)->u32_48);
  return;
}
