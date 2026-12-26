/* GT PSP EBOOT 0x001be278 - leaf helper */
#include "p2_b06_01.h"
u32 fn_str_mmoveactor_001be278(u32 value1, void *object2)
{
  (void) value1;
  Frame_001be278 frame;
  FUN_001be238(frame.slot_20, object2);
  if (frame.slot_20[0] == 0)
  {
    FUN_00257b7c(gen_str_004a2164);
  }
  FUN_001bdae0(frame.slot_20[0]);
  return FUN_4202_002579ec(frame.slot_20);
}
