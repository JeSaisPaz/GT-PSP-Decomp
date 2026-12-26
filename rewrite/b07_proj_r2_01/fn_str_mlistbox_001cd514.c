/* GT PSP EBOOT 0x001cd514 - leaf helper */
#include "b07_proj_r2_01.h"
void fn_str_mlistbox_001cd514(u8 *object, u32 value2, s32 value3, Arg3Object_2987cc *object4)
{
  Frame_001cd514 frame;
  u32 result;
  LocalView_b07_proj_r2_01_001cd514_ptr *object_ptr;
  (void) value2;
  if (value3 == 1)
  {
    FUN_001c962c(frame.slot_2c, gt_ptr_from_u32(value2));
    if (frame.slot_2c[0] == 0)
    {
      FUN_00257b7c(gen_str_004a29b8);
    }
    object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_01_001cd514_ptr, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a297c);
    }
    result = GT_LOAD_FN(Vcall_001cd514_1, GT_LOAD_P(Vtable_001cd514_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
    result = FUN_2dd3_001cb084(frame.slot_2c[0], result);
    FUN_e98c_00293a6c(&frame.slot_30, result);
    if (((void *) object) != (&frame.slot_30))
    {
      FUN_70d5_00257ad8(object, frame.slot_30);
    }
    FUN_002579ec(&frame.slot_30);
    FUN_4202_002579ec(frame.slot_2c);
  }
  return;
}
