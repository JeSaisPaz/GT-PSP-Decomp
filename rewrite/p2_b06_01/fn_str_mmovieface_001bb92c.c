/* GT PSP EBOOT 0x001bb92c - leaf helper */
#include "p2_b06_01.h"
u32 fn_str_mmovieface_001bb92c(u32 value1, void *object2)
{
  (void) object2;
  (void) value1;
  Frame_001bb92c frame;
  FUN_1eba_001bae4c(frame.slot_20, object2);
  if (frame.slot_20[0] == 0)
  {
    FUN_00257b7c(gen_str_004a1eb4);
  }
  FUN_001bb8ec(frame.slot_20[0]);
  return FUN_4202_002579ec(frame.slot_20);
}
