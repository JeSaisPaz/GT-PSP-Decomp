/* GT PSP EBOOT 0x001cb6d4 - leaf helper */
#include "b07_proj_r2_00.h"
void fn_str_mlistbox_001cb6d4(u32 value, u32 value2, s32 value3, Arg3Object_d7cd77 *object4)
{
  Frame_001cb6d4 frame;
  u32 result;
  LocalView_b07_proj_r2_00_001cb6d4_ptr *object_ptr;
  (void) value;
  (void) value2;
  if (value3 == 3)
  {
    FUN_001c962c(&frame.slot_38, gt_ptr_from_u32(value2));
    frame.slot_3c = object4->u32_4;
    thunk_FUN_3e18_00165188(&frame.slot_34, &frame.slot_3c);
    frame.slot_40 = object4->u32_8;
    thunk_FUN_3e18_00165188(frame.slot_30, &frame.slot_40);
    if (frame.slot_38 == 0)
    {
      FUN_00257b7c(gen_str_004a29b8);
    }
    object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_00_001cb6d4_ptr, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a297c);
    }
    result = GT_LOAD_FN(Vcall_001cb6d4_1, GT_LOAD_P(Vtable_001cb6d4_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
    FUN_13fb_001cb330(frame.slot_38, result, frame.slot_34, frame.slot_30);
    FUN_002579ec(frame.slot_30);
    FUN_002579ec(&frame.slot_34);
    FUN_4202_002579ec(&frame.slot_38);
  }
  return;
}
