/* GT PSP EBOOT 0x001fdb7c - leaf helper */
#include "b07_proj_04.h"
void gen_b07_proj_04_001fdb7c(u32 value, u32 value2, void *value3)
{
  Frame_001fdb7c frame;
  s32 state;
  state = FUN_e041_00161ce8(value, value2, gt_u32_from_ptr(value3));
  if (((state == 0) || ((state = FUN_00162168(value3), state == 0))) && ((state = FUN_00161ce8(value3, value2, gt_u32_from_ptr(value3)), state != 0)))
  {
    state = FUN_00164c38(value3);
    if (state != 0)
    {
      FUN_b23f_001677ac(value3, &frame.slot_20, &frame.slot_1c);
      frame.slot_14 = frame.slot_20;
      frame.slot_18 = frame.slot_1c;
      FUN_294a_001669c4(value3, 0, 0, &frame.slot_14, &frame.slot_18);
    }
  }
  FUN_00164ccc(value3, value2);
  FUN_001668f8(value3);
  return;
}
