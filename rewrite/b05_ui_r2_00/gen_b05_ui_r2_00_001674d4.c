/* GT PSP EBOOT 0x001674d4 - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_001674d4(Arg0Object_078dea *value, Arg1Object_dcc0bc *object2)
{
  Frame_001674d4 frame;
  float value_f;
  if (GT_LOAD_P(LocalView_b05_ui_r2_00_NestedView_001674d4_1, value->ptr_d0) != 0)
  {
    FUN_b940_0016635c(value, 0, 0, &frame.slot_20, frame.slot_1c);
    if (0.0f < frame.slot_20)
    {
      value_f = object2->f32_8;
      GT_LOAD_P(LocalView_b05_ui_r2_00_NestedView_001674d4_1, value->ptr_d0)->f32_10 = GenDivF(object2->f32_0, frame.slot_20);
      GT_LOAD_P(LocalView_b05_ui_r2_00_NestedView_001674d4_1, value->ptr_d0)->f32_18 = GenDivF(value_f, frame.slot_20);
    }
    else
    {
      GT_LOAD_P(LocalView_b05_ui_r2_00_NestedView_001674d4_1, value->ptr_d0)->f32_10 = GenBitsF32((u32) 0);
      GT_LOAD_P(LocalView_b05_ui_r2_00_NestedView_001674d4_1, value->ptr_d0)->f32_18 = GenBitsF32((u32) 0x3f800000);
    }
    if (0.0f < frame.slot_1c[0])
    {
      value_f = object2->f32_c;
      GT_LOAD_P(LocalView_b05_ui_r2_00_NestedView_001674d4_1, value->ptr_d0)->f32_14 = GenDivF(object2->f32_4, frame.slot_1c[0]);
      GT_LOAD_P(LocalView_b05_ui_r2_00_NestedView_001674d4_1, value->ptr_d0)->f32_1c = GenDivF(value_f, frame.slot_1c[0]);
    }
    else
    {
      GT_LOAD_P(LocalView_b05_ui_r2_00_NestedView_001674d4_1, value->ptr_d0)->f32_14 = GenBitsF32((u32) 0);
      GT_LOAD_P(LocalView_b05_ui_r2_00_NestedView_001674d4_1, value->ptr_d0)->f32_1c = GenBitsF32((u32) 0x3f800000);
    }
  }
  return;
}
