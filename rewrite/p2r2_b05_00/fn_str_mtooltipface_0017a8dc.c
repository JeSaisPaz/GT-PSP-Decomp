/* GT PSP EBOOT 0x0017a8dc - leaf helper */
#include "p2r2_b05_00.h"
u32 fn_str_mtooltipface_0017a8dc(u32 value, u32 value2, u32 value3, u32 value4)
{
  Frame_0017a8dc frame;
  (void) value;
  (void) value2;
  FUN_0017a844(frame.slot_20, gt_ptr_from_u32(value2));
  if (frame.slot_20[0] == 0)
  {
    FUN_00257b7c(gen_str_0049f400);
  }
  FUN_0017f3d0(frame.slot_20[0] + 0xf0, value3, value4);
  return FUN_4202_002579ec(frame.slot_20);
}
