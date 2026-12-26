/* GT PSP EBOOT 0x001ddabc - leaf helper */
#include "b07_proj_r2_02.h"
u32 gen_b07_proj_r2_02_001ddabc(Arg0Object_5574d9 *value, u32 value2)
{
  u8 *value_bytes = (u8 *) value;
  Frame_001ddabc frame;
  FUN_af41_001696a4(value, value2);
  value->u32_224 = 0;
  value->u32_228 = 0;
  thunk_FUN_00257ab8(frame.slot_2c, gen_arrs32_004f2ed8);
  if ((((void *) value) + 0x210) != frame.slot_2c)
  {
    FUN_8cdc_00257ad8(((void *) value) + 0x210, frame.slot_2c[0]);
  }
  FUN_002579ec(frame.slot_2c);
  thunk_FUN_00257ab8(&frame.slot_30, gen_arrs32_004f2ed8);
  if ((((void *) value) + 0x20c) != (&frame.slot_30))
  {
    FUN_70d5_00257ad8(((void *) value) + 0x20c, frame.slot_30);
  }
  FUN_002579ec(&frame.slot_30);
  thunk_FUN_00257ab8(&frame.slot_34, gen_arrs32_004f2ed8);
  if ((((void *) value) + 0x218) != (&frame.slot_34))
  {
    FUN_70d5_00257ad8(((void *) value) + 0x218, frame.slot_34);
  }
  FUN_002579ec(&frame.slot_34);
  thunk_FUN_00257ab8(&frame.slot_38, gen_arrs32_004f2ed8);
  if (((void *) (value_bytes + 0x214)) != (&frame.slot_38))
  {
    FUN_70d5_00257ad8((Arg0Object_5574d9 *) (value_bytes + 0x214), frame.slot_38);
  }
  FUN_002579ec(&frame.slot_38);
  thunk_FUN_00257ab8(&frame.slot_3c, gen_arrs32_004f2ed8);
  if (((void *) (value_bytes + 0x220)) != (&frame.slot_3c))
  {
    FUN_70d5_00257ad8((Arg0Object_5574d9 *) (value_bytes + 0x220), frame.slot_3c);
  }
  FUN_002579ec(&frame.slot_3c);
  thunk_FUN_00257ab8(&frame.slot_40, gen_arrs32_004f2ed8);
  if (((void *) (value_bytes + 0x21c)) != (&frame.slot_40))
  {
    FUN_70d5_00257ad8((Arg0Object_5574d9 *) (value_bytes + 0x21c), frame.slot_40);
  }
  return FUN_002579ec(&frame.slot_40);
}
