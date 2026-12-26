/* GT PSP EBOOT 0x001bcea8 - leaf helper */
#include "p2_b06_01.h"
u32 fn_str_mmovieface_001bcea8(u32 *object, void *object2)
{
  (void) object2;
  Frame_001bcea8 frame;
  s32 state;
  FUN_1eba_001bae4c(&frame.slot_24, object2);
  if (frame.slot_24 == 0)
  {
    FUN_00257b7c(gen_str_004a1eb4);
  }
  FUN_001bbe58(&frame.slot_2c, frame.slot_24);
  FUN_002692d4(&frame.slot_28, &frame.slot_2c);
  if (object != (&frame.slot_28))
  {
    FUN_00257ad8(object, frame.slot_28);
  }
  FUN_002579ec(&frame.slot_28);
  if (((GT_LOAD_P(u8, frame.slot_2c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_2c) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_2c) + (-0xc), frame.slot_30);
  }
  return FUN_4202_002579ec(&frame.slot_24);
}
