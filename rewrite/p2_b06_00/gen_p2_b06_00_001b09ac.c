/* GT PSP EBOOT 0x001b09ac - leaf helper */
#include "p2_b06_00.h"
u32 gen_p2_b06_00_001b09ac(u8 *value, s32 *object2)
{
  Frame_001b09ac frame;
  if ((*object2) == 0)
  {
    thunk_FUN_d970_00257ab8(frame.slot_20, gen_arrs32_004f2ed8);
  }
  else
  {
    FUN_002351f0(frame.slot_20, object2);
  }
  if (((void *) (value + 0x22c)) != frame.slot_20)
  {
    FUN_8cdc_00257ad8(value + 0x22c, frame.slot_20[0]);
  }
  return FUN_002579ec(frame.slot_20);
}
