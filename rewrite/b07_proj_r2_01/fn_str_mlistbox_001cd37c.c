/* GT PSP EBOOT 0x001cd37c - leaf helper */
#include "b07_proj_r2_01.h"
void fn_str_mlistbox_001cd37c(u8 *object, u32 value2, s32 value3, Arg3Object_5fc722 *object4)
{
  Frame_001cd37c frame;
  u32 result;
  LocalView_b07_proj_r2_01_001cd37c_ptr *object_ptr;
  (void) value2;
  if (value3 == 1)
  {
    FUN_001c962c(frame.slot_2c, gt_ptr_from_u32(value2));
    if (frame.slot_2c[0] == 0)
    {
      FUN_00257b7c(gen_str_004a29b8);
    }
    object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_01_001cd37c_ptr, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a297c);
    }
    result = GT_LOAD_FN(Vcall_001cd37c_1, GT_LOAD_P(Vtable_001cd37c_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
    result = FUN_001cb818(frame.slot_2c[0], result);
    FUN_00281b1c(&frame.slot_30, result);
    if (((void *) object) != (&frame.slot_30))
    {
      FUN_70d5_00257ad8(object, frame.slot_30);
    }
    FUN_002579ec(&frame.slot_30);
    FUN_4202_002579ec(frame.slot_2c);
  }
  return;
}
