/* GT PSP EBOOT 0x001e2460 - leaf helper */
#include "b07_proj_r2_02.h"
void fn_str_miconbox_001e2460(u32 value, u32 value2, s32 value3, Arg3Object_cd63f9 *object4)
{
  Frame_001e2460 frame;
  (void) value;
  (void) value2;
  if (value3 == 2)
  {
    FUN_001e1e50(&frame.slot_38, gt_ptr_from_u32(value2));
    frame.slot_3c = object4->u32_0;
    thunk_FUN_3e18_00165188(&frame.slot_34, &frame.slot_3c);
    frame.slot_40 = object4->u32_4;
    thunk_FUN_3e18_00165188(frame.slot_30, &frame.slot_40);
    if (frame.slot_38 == 0)
    {
      FUN_00257b7c(gen_str_004a3a10);
    }
    FUN_001e23f0(frame.slot_38, frame.slot_34, frame.slot_30[0]);
    FUN_002579ec(frame.slot_30);
    FUN_002579ec(&frame.slot_34);
    FUN_4202_002579ec(&frame.slot_38);
  }
  return;
}
