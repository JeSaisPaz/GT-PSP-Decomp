/* GT PSP EBOOT 0x001ad820 - leaf helper */
#include "p2_b06_00.h"
void fn_str_mrendercontext_001ad820(u32 value, u32 value2, s32 value3)
{
  Frame_001ad820 frame;
  (void) value;
  (void) value2;
  if (value3 == 0)
  {
    FUN_1eba_001a7370(frame.slot_20, gt_ptr_from_u32(value2));
    if (frame.slot_20[0] == 0)
    {
      FUN_00257b7c(gen_str_004a10c4);
    }
    FUN_001ad7ac(frame.slot_20[0]);
    FUN_4202_002579ec(frame.slot_20);
  }
  return;
}
