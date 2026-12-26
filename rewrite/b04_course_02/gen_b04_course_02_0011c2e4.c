/* GT PSP EBOOT 0x0011c2e4 - leaf helper */
#include "b04_course_02.h"
float gen_b04_course_02_0011c2e4(Arg0Object_1432f1 *value)
{
  LocalView_b04_course_02_0011c2e4_ptr *object_ptr;
  s32 state;
  float value_f;
  float scale_f;
  s32 status;
  s32 mode;
  scale_f = 0.0f;
  object_ptr = FUN_7699_001220ec(value->u32_8);
  value_f = (float) GT_LOAD_FN(Vcall_0011c2e4_1, GT_LOAD_P(Vtable_0011c2e4_ptr, object_ptr->ptr_0)->ptr_30)(object_ptr, 8);
  state = GT_LOAD_FN(Vcall_0011c2e4_2, GT_LOAD_P(Vtable_0011c2e4_ptr, object_ptr->ptr_0)->ptr_1c)(object_ptr, 0x19);
  if (state != 0)
  {
    scale_f = GenMulF(GenMulF(value_f, -3.1415927f), 0.5f);
  }
  status = GT_LOAD_FN(Vcall_0011c2e4_2, GT_LOAD_P(Vtable_0011c2e4_ptr, object_ptr->ptr_0)->ptr_28)(object_ptr, 0x1c);
  if (status == 0)
  {
    (void) status;
  }
  else
  {
    value->u8_10 = 1;
    (void) status;
  }
  mode = GT_LOAD_FN(Vcall_0011c2e4_2, GT_LOAD_P(Vtable_0011c2e4_ptr, object_ptr->ptr_0)->ptr_28)(object_ptr, 0x19);
  if (mode != 0)
  {
    value->u8_10 = 0;
  }
  if (value->u8_10 != '\0')
  {
    scale_f = value->f32_c;
  }
  if (gen_u8_004ee8a0 != '\0')
  {
    scale_f = 0.0f;
  }
  return scale_f;
}
