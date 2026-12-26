/* GT PSP EBOOT 0x0017c470 - leaf helper */
#include "p2r2_b05_00.h"
u32 fn_str_mtooltipface_0017c470(u32 *object, void *object2)
{
  Frame_0017c470 frame;
  u32 result;
  FUN_0017a844(&frame.slot_20, object2);
  if (frame.slot_20 == 0)
  {
    FUN_00257b7c(gen_str_0049f400);
  }
  result = FUN_0017a39c(gt_ptr_from_u32(frame.slot_20));
  FUN_00281b1c(frame.slot_1c, result);
  if (object != frame.slot_1c)
  {
    FUN_8cdc_00257ad8(object, frame.slot_1c[0]);
  }
  FUN_002579ec(frame.slot_1c);
  return FUN_4202_002579ec(&frame.slot_20);
}
