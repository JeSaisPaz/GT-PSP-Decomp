/* GT PSP EBOOT 0x00167410 - leaf helper */
#include "b05_ui_r2_00.h"
Arg0Object_dcc0bc *gen_b05_ui_r2_00_00167410(Arg0Object_dcc0bc *object, Arg1Object_c36076 *value2)
{
  Frame_00167410 frame;
  LocalView_b05_ui_r2_00_00167410_tmp *object_ptr;
  float value_f;
  FUN_b940_0016635c(value2, 0, 0, &frame.slot_20, frame.slot_1c);
  object->f32_0 = 0.0f;
  object->f32_4 = 0.0f;
  object->f32_8 = frame.slot_20;
  object->f32_c = frame.slot_1c[0];
  object_ptr = GT_LOAD_P(LocalView_b05_ui_r2_00_00167410_tmp, value2->ptr_d0);
  if (object_ptr != 0)
  {
    if (frame.slot_20 <= 0.0f)
    {
      if (frame.slot_1c[0] <= 0.0f)
      {
        return object;
      }
      value_f = object_ptr->f32_10;
    }
    else
    {
      value_f = object_ptr->f32_10;
    }
    object->f32_0 = GenMulF(frame.slot_20, value_f);
    object->f32_4 = GenMulF(GT_LOAD_P(LocalView_b05_ui_r2_00_00167410_tmp, value2->ptr_d0)->f32_14, frame.slot_1c[0]);
    object->f32_8 = GenMulF(GT_LOAD_P(LocalView_b05_ui_r2_00_00167410_tmp, value2->ptr_d0)->f32_18, frame.slot_20);
    object->f32_c = GenMulF(GT_LOAD_P(LocalView_b05_ui_r2_00_00167410_tmp, value2->ptr_d0)->f32_1c, frame.slot_1c[0]);
  }
  return object;
}
