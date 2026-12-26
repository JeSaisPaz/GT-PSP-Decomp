/* GT PSP EBOOT 0x001d94ec - leaf helper */
#include "b07_proj_r2_01.h"
void fn_str_mimageshape_001d94ec(u32 value, u32 value2, s32 value3, void *value4)
{
  Frame_001d94ec frame;
  s32 result;
  (void) value;
  (void) value2;
  if (value3 == 1)
  {
    FUN_001d73b4(frame.slot_20, gt_ptr_from_u32(value2));
    result = frame.slot_20[0];
    if (frame.slot_20[0] == 0)
    {
      FUN_00257b7c(gen_str_004a352c);
    }
    FUN_001d8e68(result, value4);
    if (frame.slot_20[0] == 0)
    {
      FUN_00257b7c(gen_str_004a352c);
    }
    FUN_001d714c(frame.slot_20[0], 0, 0, 1);
    FUN_4202_002579ec(frame.slot_20);
  }
  return;
}
