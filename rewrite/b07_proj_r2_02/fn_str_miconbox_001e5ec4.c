/* GT PSP EBOOT 0x001e5ec4 - leaf helper */
#include "b07_proj_r2_02.h"
void fn_str_miconbox_001e5ec4(u8 *object, u32 value2, s32 value3, Arg3Object_d70f2c *object4)
{
  Frame_001e5ec4 frame;
  u32 result;
  LocalView_b07_proj_r2_02_001e5ec4_ptr *object_ptr;
  (void) value2;
  if (value3 == 1)
  {
    FUN_001e1e50(frame.slot_2c, gt_ptr_from_u32(value2));
    if (frame.slot_2c[0] == 0)
    {
      FUN_00257b7c(gen_str_004a3a10);
    }
    object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_02_001e5ec4_ptr, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a38d8);
    }
    result = GT_LOAD_FN(Vcall_001e5ec4_1, GT_LOAD_P(Vtable_001e5ec4_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
    result = FUN_543d_001e2c80(frame.slot_2c[0], result);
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
