/* GT PSP EBOOT 0x001e2fa0 - leaf helper */
#include "b07_proj_r2_02.h"
void fn_str_miconbox_001e2fa0(u32 value, u32 value2, s32 value3, u32 value4)
{
  Frame_001e2fa0 frame;
  (void) value;
  (void) value2;
  if (value3 == 1)
  {
    FUN_001e1e50(&frame.slot_20, gt_ptr_from_u32(value2));
    FUN_001a7370(frame.slot_1c, value4);
    if (frame.slot_20 == 0)
    {
      FUN_00257b7c(gen_str_004a3a10);
    }
    FUN_001e2eec(frame.slot_20, frame.slot_1c[0]);
    FUN_002579ec(frame.slot_1c);
    FUN_4202_002579ec(&frame.slot_20);
  }
  return;
}
