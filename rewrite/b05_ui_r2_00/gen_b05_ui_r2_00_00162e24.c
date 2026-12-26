/* GT PSP EBOOT 0x00162e24 - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_00162e24(Arg0Object_c6aa03 *value, float *object2, float *object3)
{
  s32 state;
  state = FUN_00162174(value);
  if (state != 0)
  {
    if (object2 != 0)
    {
      if (GT_LOAD_P(LocalView_b05_ui_r2_00_NestedView_00162e24_1, value->ptr_80)->f32_0 != (*object2))
      {
        GT_LOAD_P(LocalView_b05_ui_r2_00_NestedView_00162e24_1, value->ptr_80)->f32_0 = *object2;
        value->u32_e4 = value->u32_e4 | 4;
      }
    }
    if (object3 != 0)
    {
      if (GT_LOAD_P(LocalView_b05_ui_r2_00_NestedView_00162e24_1, value->ptr_80)->f32_4 != (*object3))
      {
        GT_LOAD_P(LocalView_b05_ui_r2_00_NestedView_00162e24_1, value->ptr_80)->f32_4 = *object3;
        value->u32_e4 = value->u32_e4 | 4;
      }
    }
  }
  return;
}
