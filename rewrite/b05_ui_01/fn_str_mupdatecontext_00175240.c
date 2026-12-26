/* GT PSP EBOOT 0x00175240 - leaf helper */
#include "b05_ui_01.h"
void fn_str_mupdatecontext_00175240(u8 *object, u32 value2, s32 value3, Arg3Object_54424c *object4)
{
  Frame_00175240 frame;
  u32 result;
  LocalView_b05_ui_01_00175240_ptr *object_ptr;
  (void) value2;
  if (value3 == 1)
  {
    FUN_00174000(frame.slot_2c, gt_ptr_from_u32(value2));
    if (frame.slot_2c[0] == 0)
    {
      FUN_00257b7c(gen_str_0049ef94);
    }
    object_ptr = GT_LOAD_P(LocalView_b05_ui_01_00175240_ptr, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049ef84);
    }
    result = GT_LOAD_FN(Vcall_00175240_1, GT_LOAD_P(Vtable_00175240_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
    result = FUN_00173280(frame.slot_2c[0], result);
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
