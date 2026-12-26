/* GT PSP EBOOT 0x001fd4dc - leaf helper */
#include "b07_proj_04.h"
void fn_str_mcomposite_001fd4dc(u32 value, u32 value2, s32 value3, u32 value4)
{
  Frame_001fd4dc frame;
  (void) value;
  (void) value2;
  if (0 < value3)
  {
    FUN_1eba_001fd338(&frame.slot_20, gt_ptr_from_u32(value2));
    FUN_70d5_00165244(frame.slot_1c, value4);
    if (frame.slot_20 == 0)
    {
      FUN_00257b7c(gen_str_004a4b14);
    }
    FUN_001fc3f8(frame.slot_20, frame.slot_1c[0]);
    FUN_002579ec(frame.slot_1c);
    FUN_4202_002579ec(&frame.slot_20);
  }
  return;
}
