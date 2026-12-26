/* GT PSP EBOOT 0x001bc094 - leaf helper */
#include "p2_b06_01.h"
void fn_str_mmovieface_001bc094(u32 *object, u32 value2, s32 value3, Arg3Object_883d2a *object4)
{
  Frame_001bc094 frame;
  u32 result;
  u64 code;
  LocalView_p2_b06_01_001bc094_ptr *object_ptr;
  (void) value2;
  if (0 < value3)
  {
    FUN_1eba_001bae4c(&frame.slot_30, gt_ptr_from_u32(value2));
    if (frame.slot_30 == 0)
    {
      FUN_00257b7c(gen_str_004a1eb4);
    }
    object_ptr = GT_LOAD_P(LocalView_p2_b06_01_001bc094_ptr, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a1e6c);
    }
    code = GT_LOAD_FN(Vcall_001bc094_1, GT_LOAD_P(Vtable_001bc094_ptr, object_ptr->ptr_0)->ptr_40)(object_ptr);
    result = FUN_001bb318(frame.slot_30, 0, (u32) code, (u32) (code >> 32));
    FUN_00281b1c(frame.slot_2c, result);
    if (object != frame.slot_2c)
    {
      FUN_8cdc_00257ad8(object, frame.slot_2c[0]);
    }
    FUN_002579ec(frame.slot_2c);
    FUN_4202_002579ec(&frame.slot_30);
  }
  return;
}
