/* GT PSP EBOOT 0x001c1cb8 - leaf helper */
#include "b07_proj_r2_00.h"
u32 fn_str_mmanager_001c1cb8(u32 value1, void *object2)
{
  (void) value1;
  Frame_001c1cb8 frame;
  FUN_001c1850(frame.slot_20, object2);
  if (frame.slot_20[0] == 0)
  {
    FUN_00257b7c(gen_str_004a23a0);
  }
  FUN_001c0fdc(frame.slot_20[0]);
  return FUN_4202_002579ec(frame.slot_20);
}
