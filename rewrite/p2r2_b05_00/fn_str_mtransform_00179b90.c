/* GT PSP EBOOT 0x00179b90 - leaf helper */
#include "p2r2_b05_00.h"
u32 fn_str_mtransform_00179b90(u32 value1, void *object2)
{
  (void) value1;
  Frame_00179b90 frame;
  FUN_00179b50(frame.slot_20, object2);
  if (frame.slot_20[0] == 0)
  {
    FUN_00257b7c(gen_str_0049f34c);
  }
  FUN_00179738(frame.slot_20[0]);
  return FUN_4202_002579ec(frame.slot_20);
}
