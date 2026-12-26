/* GT PSP EBOOT 0x001dae70 - leaf helper */
#include "b07_proj_r2_01.h"
void fn_str_mimageshape_001dae70(u32 value, u32 value2, s32 value3, void *value4)
{
  Frame_001dae70 frame;
  s32 result;
  (void) value;
  (void) value2;
  if (value3 == 2)
  {
    FUN_001d73b4(frame.slot_20, gt_ptr_from_u32(value2));
    result = frame.slot_20[0];
    if (frame.slot_20[0] == 0)
    {
      FUN_00257b7c(gen_str_004a352c);
    }
    FUN_001dabd4(result, value4);
    result = frame.slot_20[0];
    if (frame.slot_20[0] == 0)
    {
      FUN_00257b7c(gen_str_004a352c);
    }
    FUN_001da324(result, (void *) (((u8 *) value4) + 4));
    if (frame.slot_20[0] == 0)
    {
      FUN_00257b7c(gen_str_004a352c);
    }
    FUN_001d714c(frame.slot_20[0], 1, 1, 0);
    FUN_4202_002579ec(frame.slot_20);
  }
  return;
}
