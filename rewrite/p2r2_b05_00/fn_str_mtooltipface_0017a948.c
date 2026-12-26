/* GT PSP EBOOT 0x0017a948 - leaf helper */
#include "p2r2_b05_00.h"
u32 fn_str_mtooltipface_0017a948(u32 value1, void *object2)
{
  (void) value1;
  Frame_0017a948 frame;
  FUN_0017a844(frame.slot_20, object2);
  if (frame.slot_20[0] == 0)
  {
    FUN_00257b7c(gen_str_0049f400);
  }
  FUN_0017a2e0(frame.slot_20[0]);
  return FUN_4202_002579ec(frame.slot_20);
}
