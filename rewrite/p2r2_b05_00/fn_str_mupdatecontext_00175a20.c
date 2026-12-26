/* GT PSP EBOOT 0x00175a20 - leaf helper */
#include "p2r2_b05_00.h"
u32 fn_str_mupdatecontext_00175a20(u32 value1, void *object2)
{
  (void) value1;
  Frame_00175a20 frame;
  FUN_00174000(frame.slot_20, object2);
  if (frame.slot_20[0] == 0)
  {
    FUN_00257b7c(gen_str_0049ef94);
  }
  FUN_0017599c(frame.slot_20[0]);
  return FUN_4202_002579ec(frame.slot_20);
}
