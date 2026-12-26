/* GT PSP EBOOT 0x0020c5b8 - leaf helper */
#include "p2_b08_00.h"
u32 gen_p2_b08_00_0020c5b8(Arg0Object_237269 *value)
{
  u8 *value_bytes = (u8 *) value;
  Frame_0020c5b8 frame;
  value->u32_60 = value->u32_60 & 0xfff3ffff;
  if (value->s32_74 != 0)
  {
    FUN_fix7dea33_00257930(value->s32_74);
  }
  value->u32_74 = 0;
  thunk_FUN_d970_00257ab8(&frame.slot_24, gen_arrs32_004f2ed8);
  if ((((void *) value) + 0x64) != (&frame.slot_24))
  {
    FUN_00257ad8(((void *) value) + 0x64, frame.slot_24);
  }
  FUN_002579ec(&frame.slot_24);
  thunk_FUN_d970_00257ab8(&frame.slot_28, gen_arrs32_004f2ed8);
  if ((((void *) value) + 0x68) != (&frame.slot_28))
  {
    FUN_00257ad8(((void *) value) + 0x68, frame.slot_28);
  }
  FUN_002579ec(&frame.slot_28);
  thunk_FUN_d970_00257ab8(&frame.slot_2c, gen_arrs32_004f2ed8);
  if ((((void *) value) + 0x6c) != (&frame.slot_2c))
  {
    FUN_00257ad8(((void *) value) + 0x6c, frame.slot_2c);
  }
  FUN_002579ec(&frame.slot_2c);
  thunk_FUN_d970_00257ab8(&frame.slot_30, gen_arrs32_004f2ed8);
  if (((void *) (value_bytes + 0x70)) != (&frame.slot_30))
  {
    FUN_00257ad8((Arg0Object_237269 *) (value_bytes + 0x70), frame.slot_30);
  }
  return FUN_002579ec(&frame.slot_30);
}
