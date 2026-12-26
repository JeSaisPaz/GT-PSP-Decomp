/* GT PSP EBOOT 0x001afce4 - leaf helper */
#include "p2_b06_00.h"
u32 fn_str_mproject_001afce4(u32 *object, void *object2)
{
  Frame_001afce4 frame;
  s32 state;
  FUN_001af840(&frame.slot_2c, object2);
  if (frame.slot_2c == 0)
  {
    FUN_00257b7c(gen_str_004a167c);
  }
  FUN_001af560(&frame.slot_28, frame.slot_2c);
  FUN_002692d4(&frame.slot_24, &frame.slot_28);
  if (object != (&frame.slot_24))
  {
    FUN_00257ad8(object, frame.slot_24);
  }
  FUN_002579ec(&frame.slot_24);
  if (((GT_LOAD_P(u8, frame.slot_28) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_28) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_28) + (-0xc), frame.slot_30);
  }
  return FUN_4202_002579ec(&frame.slot_2c);
}
