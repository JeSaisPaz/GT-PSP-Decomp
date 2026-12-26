/* GT PSP EBOOT 0x001fe4c8 - leaf helper */
#include "b07_proj_04.h"
u32 fn_str_mcomposite_001fe4c8(u32 *object, void *object2)
{
  Frame_001fe4c8 frame;
  FUN_1eba_001fd338(frame.slot_28, object2);
  if (GT_LOAD_P(LocalView_b07_proj_04_NestedView_001fe4c8_1, frame.slot_28[0]) == 0)
  {
    FUN_00257b7c(gen_str_004a4b14);
  }
  frame.slot_30 = GT_LOAD_P(LocalView_b07_proj_04_NestedView_001fe4c8_1, frame.slot_28[0])->u32_f8;
  thunk_FUN_6c6e_00272aac(&frame.slot_2c, &frame.slot_30);
  if (object != (&frame.slot_2c))
  {
    FUN_70d5_00257ad8(object, frame.slot_2c);
  }
  FUN_002579ec(&frame.slot_2c);
  return FUN_002579ec(frame.slot_28);
}
