/* GT PSP EBOOT 0x0017e144 - leaf helper */
#include "p2r2_b05_00.h"
u32 gen_p2r2_b05_00_0017e144(u8 *value, u32 value2)
{
  Frame_0017e144 frame;
  s32 state;
  FUN_0017a3d0(value);
  FUN_00381eb8(&frame.slot_34, gen_arru8_00487f14, frame.slot_3f);
  FUN_6c6e_0017b1d8(value, &frame.slot_34);
  if (((GT_LOAD_P(u8, frame.slot_34) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_34) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_34) + (-0xc), &frame.slot_40);
  }
  FUN_001696a4(value, value2);
  thunk_FUN_00257ab8(&frame.slot_38, gen_arrs32_004f2ed8);
  if (((void *) (value + 500)) != (&frame.slot_38))
  {
    FUN_00257ad8(value + 500, frame.slot_38);
  }
  FUN_002579ec(&frame.slot_38);
  thunk_FUN_00257ab8(&frame.slot_3c, gen_arrs32_004f2ed8);
  if (((void *) (value + 0x1f8)) != (&frame.slot_3c))
  {
    FUN_00257ad8(value + 0x1f8, frame.slot_3c);
  }
  return FUN_002579ec(&frame.slot_3c);
}
