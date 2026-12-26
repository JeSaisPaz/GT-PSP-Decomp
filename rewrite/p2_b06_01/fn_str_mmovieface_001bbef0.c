/* GT PSP EBOOT 0x001bbef0 - leaf helper */
#include "p2_b06_01.h"
u32 fn_str_mmovieface_001bbef0(u32 *object, void *object2)
{
  (void) object2;
  Frame_001bbef0 frame;
  FUN_1eba_001bae4c(&frame.slot_20, object2);
  if (frame.slot_20 == 0)
  {
    FUN_00257b7c(gen_str_004a1eb4);
  }
  FUN_0027f160(frame.slot_1c, FUN_001bb1b0(frame.slot_20));
  if (object != frame.slot_1c)
  {
    FUN_8cdc_00257ad8(object, frame.slot_1c[0]);
  }
  FUN_002579ec(frame.slot_1c);
  return FUN_4202_002579ec(&frame.slot_20);
}
