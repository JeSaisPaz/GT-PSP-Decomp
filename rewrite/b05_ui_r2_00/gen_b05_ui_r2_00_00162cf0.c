/* GT PSP EBOOT 0x00162cf0 - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_00162cf0(float fvalue, float fvalue2, Arg2Object_0c4406 *value3)
{
  LocalView_b05_ui_r2_00_00162cf0_tmp *object_ptr;
  float value_f;
  s32 state;
  state = FUN_b30d_00162174(value3);
  if (state != 0)
  {
    if (fvalue < 0.0f)
    {
      fvalue = 0.0f;
    }
    if (fvalue2 < 0.0f)
    {
      fvalue2 = 0.0f;
    }
    object_ptr = GT_LOAD_P(LocalView_b05_ui_r2_00_00162cf0_tmp, value3->ptr_80);
    if (fvalue == object_ptr->f32_8)
    {
      value_f = object_ptr->f32_c;
    }
    else
    {
      object_ptr->f32_8 = fvalue;
      object_ptr = GT_LOAD_P(LocalView_b05_ui_r2_00_00162cf0_tmp, value3->ptr_80);
      value3->u32_e4 = value3->u32_e4 | 4;
      value_f = object_ptr->f32_c;
    }
    if (fvalue2 != value_f)
    {
      object_ptr->f32_c = fvalue2;
      value3->u32_e4 = value3->u32_e4 | 4;
    }
  }
  return;
}
