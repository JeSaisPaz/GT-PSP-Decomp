/* GT PSP EBOOT 0x00169fcc - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_00169fcc(u32 *object, u32 value2, s32 value3, s32 *object4)
{
  Frame_00169fcc frame;
  s32 offset;
  (void) value2;
  if (value3 == 0)
  {
    FUN_70d5_00165244(&frame.slot_40, value2);
    if (GT_LOAD_P(LocalView_b05_ui_r2_00_NestedView_00169fcc_1, frame.slot_40) == 0)
    {
      FUN_00257b7c(gen_str_0049e880);
      frame.slot_3c = 0x24020001;
    }
    else
    {
      frame.slot_3c = GT_LOAD_P(LocalView_b05_ui_r2_00_NestedView_00169fcc_1, frame.slot_40)->u32_90;
    }
    thunk_FUN_32e0_00257ab8(&frame.slot_38, &frame.slot_3c);
    if (object != (&frame.slot_38))
    {
      FUN_70d5_00257ad8(object, frame.slot_38);
    }
    FUN_002579ec(&frame.slot_38);
    FUN_002579ec(&frame.slot_40);
  }
  else
    if (value3 == 1)
  {
    FUN_70d5_00165244(&frame.slot_34, value2);
    offset = frame.slot_34;
    if (frame.slot_34 == 0)
    {
      FUN_00257b7c(gen_str_0049e880);
    }
    FUN_001b4ba0(offset + 0x84);
    if ((*object4) != 0)
    {
      FUN_6c6e_0020bd80(frame.slot_30, object4);
      if (frame.slot_34 == 0)
      {
        FUN_70d5_00257b7c(gen_str_0049e880, frame.slot_30[0]);
      }
      FUN_001b4f30(frame.slot_34 + 0x84, frame.slot_30[0]);
      FUN_002579ec(frame.slot_30);
    }
    FUN_4202_002579ec(&frame.slot_34);
  }
  return;
}
