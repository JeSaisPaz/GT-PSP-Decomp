/* GT PSP EBOOT 0x001fe244 - leaf helper */
#include "b07_proj_04.h"
u32 gen_b07_proj_04_001fe244(Arg0Object_a8dc6c *value, u32 value2)
{
  Frame_001fe244 frame;
  FUN_af41_001696a4(value, value2);
  value->u32_114 = 0;
  thunk_FUN_00257ab8(frame.slot_2c, gen_arrs32_004f2ed8);
  if ((((void *) value) + 0x108) != frame.slot_2c)
  {
    FUN_8cdc_00257ad8(((void *) value) + 0x108, frame.slot_2c[0]);
  }
  FUN_002579ec(frame.slot_2c);
  thunk_FUN_00257ab8(&frame.slot_30, gen_arrs32_004f2ed8);
  if ((((void *) value) + 0x10c) != (&frame.slot_30))
  {
    FUN_70d5_00257ad8(((void *) value) + 0x10c, frame.slot_30);
  }
  return FUN_002579ec(&frame.slot_30);
}
