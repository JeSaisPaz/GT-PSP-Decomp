/* GT PSP EBOOT 0x001ef610 - leaf helper */
#include "b07_proj_03.h"
u32 gen_b07_proj_03_001ef610(u8 *value, u32 value2)
{
  Frame_001ef610 frame;
  FUN_001ddabc(value, value2);
  thunk_FUN_d970_00257ab8(&frame.slot_24, gen_arrs32_004f2ed8);
  if (((void *) (value + 0x24c)) != (&frame.slot_24))
  {
    FUN_70d5_00257ad8(value + 0x24c, frame.slot_24);
  }
  FUN_002579ec(&frame.slot_24);
  thunk_FUN_d970_00257ab8(&frame.slot_28, gen_arrs32_004f2ed8);
  if (((void *) (value + 0x250)) != (&frame.slot_28))
  {
    FUN_70d5_00257ad8(value + 0x250, frame.slot_28);
  }
  FUN_002579ec(&frame.slot_28);
  thunk_FUN_d970_00257ab8(&frame.slot_2c, gen_arrs32_004f2ed8);
  if (((void *) (value + 0x254)) != (&frame.slot_2c))
  {
    FUN_70d5_00257ad8(value + 0x254, frame.slot_2c);
  }
  FUN_002579ec(&frame.slot_2c);
  thunk_FUN_d970_00257ab8(&frame.slot_30, gen_arrs32_004f2ed8);
  if (((void *) (value + 600)) != (&frame.slot_30))
  {
    FUN_70d5_00257ad8(value + 600, frame.slot_30);
  }
  FUN_002579ec(&frame.slot_30);
  thunk_FUN_d970_00257ab8(&frame.slot_34, gen_arrs32_004f2ed8);
  if (((void *) (value + 0x25c)) != (&frame.slot_34))
  {
    FUN_70d5_00257ad8(value + 0x25c, frame.slot_34);
  }
  FUN_002579ec(&frame.slot_34);
  thunk_FUN_d970_00257ab8(&frame.slot_38, gen_arrs32_004f2ed8);
  if (((void *) (value + 0x260)) != (&frame.slot_38))
  {
    FUN_70d5_00257ad8(value + 0x260, frame.slot_38);
  }
  FUN_002579ec(&frame.slot_38);
  thunk_FUN_d970_00257ab8(&frame.slot_3c, gen_arrs32_004f2ed8);
  if (((void *) (value + 0x264)) != (&frame.slot_3c))
  {
    FUN_70d5_00257ad8(value + 0x264, frame.slot_3c);
  }
  FUN_002579ec(&frame.slot_3c);
  thunk_FUN_d970_00257ab8(&frame.slot_40, gen_arrs32_004f2ed8);
  if (((void *) (value + 0x268)) != (&frame.slot_40))
  {
    FUN_70d5_00257ad8(value + 0x268, frame.slot_40);
  }
  return FUN_002579ec(&frame.slot_40);
}
