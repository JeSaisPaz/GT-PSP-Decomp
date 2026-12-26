/* GT PSP EBOOT 0x001b5700 - leaf helper */
#include "g2m_b06.h"
u32 fn_str_mnodegroup_001b5700(u32 *object, void *object2)
{
  Frame_001b5700 frame;
  FUN_001b5660(frame.slot_28, object2);
  if (GT_LOAD_P(LocalView_g2m_b06_NestedView_001b5700_1, frame.slot_28[0]) == 0)
  {
    FUN_00257b7c(gen_str_004a1b6c);
  }
  frame.slot_30 = GT_LOAD_P(LocalView_g2m_b06_NestedView_001b5700_1, frame.slot_28[0])->u32_74;
  thunk_FUN_00257ab8(&frame.slot_2c, &frame.slot_30);
  if (object != (&frame.slot_2c))
  {
    FUN_70d5_00257ad8(object, frame.slot_2c);
  }
  FUN_002579ec(&frame.slot_2c);
  return FUN_002579ec(frame.slot_28);
}
