/* GT PSP EBOOT 0x001da5c0 - leaf helper */
#include "b07_proj_r2_01.h"
u32 fn_str_mimageshape_001da5c0(u8 *object, u32 value2, s32 value3, void *value4)
{
  Frame_001da5c0 frame;
  (void) value2;
  FUN_001d73b4(frame.slot_2c, gt_ptr_from_u32(value2));
  if (value3 == 0)
  {
    if (frame.slot_2c[0] == 0)
    {
      FUN_70d5_00257b7c(gen_str_004a352c, 0);
    }
    FUN_001d9ea4(&frame.slot_30, frame.slot_2c[0]);
    if (((void *) object) != (&frame.slot_30))
    {
      FUN_70d5_00257ad8(object, frame.slot_30);
    }
    FUN_002579ec(&frame.slot_30);
  }
  else
    if (value3 == 1)
  {
    if (frame.slot_2c[0] == 0)
    {
      FUN_00257b7c(gen_str_004a352c);
    }
    FUN_001da324(frame.slot_2c[0], value4);
  }
  return FUN_4202_002579ec(frame.slot_2c);
}
