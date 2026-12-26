/* GT PSP EBOOT 0x001de788 - leaf helper */
#include "b07_proj_r2_02.h"
void fn_str_mimageface_001de788(u32 value, u32 value2, s32 value3, Arg3Object_3fdbb1 *object4)
{
  Frame_001de788 frame;
  s32 state;
  LocalView_b07_proj_r2_02_001de788_ptr *object_ptr;
  (void) value;
  if (0 < value3)
  {
    object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_02_001de788_ptr, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a3770);
    }
    GT_LOAD_FN(Vcall_001de788_1, GT_LOAD_P(Vtable_001de788_ptr, object_ptr->ptr_0)->ptr_c)(frame.slot_18, object_ptr);
    FUN_70d5_001dd104(&frame.slot_1c, value2);
    if (frame.slot_1c == 0)
    {
      FUN_00257b7c(gen_str_004a37a4);
    }
    FUN_001ddc08(frame.slot_1c, GT_LOAD_P(u8, frame.slot_18[0]), *((u32 *) (GT_LOAD_P(u8, frame.slot_18[0]) + (-0xc))));
    FUN_4202_002579ec(&frame.slot_1c);
    if (((GT_LOAD_P(u8, frame.slot_18[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_18[0]) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_18[0]) + (-0xc), frame.slot_20);
    }
  }
  return;
}
