/* GT PSP EBOOT 0x001cb2b0 - leaf helper */
#include "b07_proj_r2_00.h"
void fn_str_mlistbox_001cb2b0(u32 value, u32 value2, s32 value3, u32 value4)
{
  Frame_001cb2b0 frame;
  (void) value;
  (void) value2;
  if (value3 == 1)
  {
    FUN_001c962c(&frame.slot_20, gt_ptr_from_u32(value2));
    FUN_001a7370(frame.slot_1c, value4);
    if (frame.slot_20 == 0)
    {
      FUN_00257b7c(gen_str_004a29b8);
    }
    FUN_0670_001cb190(frame.slot_20, frame.slot_1c[0]);
    FUN_002579ec(frame.slot_1c);
    FUN_4202_002579ec(&frame.slot_20);
  }
  return;
}
