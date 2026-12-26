/* GT PSP EBOOT 0x00162bf0 - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_00162bf0(float fvalue, float fvalue2, Arg2Object_656b14 *value3)
{
  s32 state;
  state = FUN_b30d_00162174(value3);
  if (state != 0)
  {
    if (0.0f <= fvalue)
    {
      GT_LOAD_P(LocalView_b05_ui_r2_00_NestedView_00162bf0_1, value3->ptr_80)->f32_10 = fvalue;
    }
    else
    {
      GT_LOAD_P(LocalView_b05_ui_r2_00_NestedView_00162bf0_1, value3->ptr_80)->f32_10 = GenBitsF32((u32) 0);
    }
    if (0.0f <= fvalue2)
    {
      GT_LOAD_P(LocalView_b05_ui_r2_00_NestedView_00162bf0_1, value3->ptr_80)->f32_14 = fvalue2;
    }
    else
    {
      GT_LOAD_P(LocalView_b05_ui_r2_00_NestedView_00162bf0_1, value3->ptr_80)->f32_14 = GenBitsF32((u32) 0);
    }
  }
  return;
}
