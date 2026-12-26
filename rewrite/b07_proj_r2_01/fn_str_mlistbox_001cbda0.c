/* GT PSP EBOOT 0x001cbda0 - leaf helper */
#include "b07_proj_r2_01.h"
void fn_str_mlistbox_001cbda0(u32 value, u32 value2, s32 value3, Arg3Object_cd63f9 *object4)
{
  Frame_001cbda0 frame;
  (void) value;
  (void) value2;
  if (value3 == 2)
  {
    FUN_001c962c(&frame.slot_38, gt_ptr_from_u32(value2));
    frame.slot_3c = object4->u32_0;
    thunk_FUN_3e18_00165188(&frame.slot_34, &frame.slot_3c);
    frame.slot_40 = object4->u32_4;
    thunk_FUN_3e18_00165188(frame.slot_30, &frame.slot_40);
    if (frame.slot_38 == 0)
    {
      FUN_00257b7c(gen_str_004a29b8);
    }
    FUN_001cbd28(frame.slot_38, frame.slot_34, frame.slot_30[0]);
    FUN_002579ec(frame.slot_30);
    FUN_002579ec(&frame.slot_34);
    FUN_4202_002579ec(&frame.slot_38);
  }
  return;
}
