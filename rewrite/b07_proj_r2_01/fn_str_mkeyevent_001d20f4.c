/* GT PSP EBOOT 0x001d20f4 - leaf helper */
#include "b07_proj_r2_01.h"
u32 fn_str_mkeyevent_001d20f4(u32 *object, void *object2)
{
  Frame_001d20f4 frame;
  FUN_001d1df4(&frame.slot_20, object2);
  if (GT_LOAD_P(LocalView_b07_proj_r2_01_NestedView_001d20f4_1, frame.slot_20) == 0)
  {
    FUN_00257b7c(gen_str_004a2e2c);
  }
  GT_STORE_P(frame.slot_1c , GT_LOAD_P(void, GT_LOAD_P(LocalView_b07_proj_r2_01_NestedView_001d20f4_1, frame.slot_20)->voidptr_24));
  if ((GT_LOAD_P(LocalView_b07_proj_r2_01_NestedView_001d20f4_2, frame.slot_1c) == 0) || (GT_LOAD_P(LocalView_b07_proj_r2_01_NestedView_001d20f4_2, frame.slot_1c)->s32_4 == 0))
  {
    GT_STORE_P(frame.slot_1c , 0);
  }
  thunk_FUN_6c6e_00272aac(frame.slot_18, &frame.slot_1c);
  if (object != frame.slot_18)
  {
    FUN_8cdc_00257ad8(object, frame.slot_18[0]);
  }
  FUN_002579ec(frame.slot_18);
  return FUN_002579ec(&frame.slot_20);
}
