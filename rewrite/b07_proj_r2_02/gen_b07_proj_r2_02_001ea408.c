/* GT PSP EBOOT 0x001ea408 - leaf helper */
#include "b07_proj_r2_02.h"
u32 gen_b07_proj_r2_02_001ea408(u8 *value, u32 value2)
{
  Frame_001ea408 frame;
  FUN_001ddabc(value, value2);
  thunk_FUN_00257ab8(frame.slot_2c, gen_arrs32_004f2ed8);
  if (((void *) (value + 0x240)) != frame.slot_2c)
  {
    FUN_8cdc_00257ad8(value + 0x240, frame.slot_2c[0]);
  }
  FUN_002579ec(frame.slot_2c);
  thunk_FUN_00257ab8(&frame.slot_30, gen_arrs32_004f2ed8);
  if (((void *) (value + 0x244)) != (&frame.slot_30))
  {
    FUN_70d5_00257ad8(value + 0x244, frame.slot_30);
  }
  return FUN_002579ec(&frame.slot_30);
}
