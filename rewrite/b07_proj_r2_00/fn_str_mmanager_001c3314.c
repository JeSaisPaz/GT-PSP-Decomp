/* GT PSP EBOOT 0x001c3314 - leaf helper */
#include "b07_proj_r2_00.h"
void fn_str_mmanager_001c3314(u32 *object, u32 value2, s32 value3, Arg3Object_42ab8b *object4)
{
  Frame_001c3314 frame;
  s32 state;
  LocalView_b07_proj_r2_00_001c3314_ptr *object_ptr;
  (void) value2;
  if (value3 == 1)
  {
    FUN_70d5_001c1850(&frame.slot_24, value2);
    if (frame.slot_24 == 0)
    {
      FUN_00257b7c(gen_str_004a23a0);
      object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_00_001c3314_ptr, object4->ptr_0);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_00_001c3314_ptr, object4->ptr_0);
    }
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a2304);
      state = 0;
    }
    else
    {
      state = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_001c3314_ptr, object_ptr->ptr_0);
    }
    GT_LOAD_FN(Vcall_001c3314_1, GT_LOAD_P(Vtable_001c3314_ptr, object_ptr->ptr_0)->ptr_c)(&frame.slot_2c, object_ptr);
    FUN_001c3234(&frame.slot_28, frame.slot_24, &frame.slot_2c);
    if (object != (&frame.slot_28))
    {
      FUN_70d5_00257ad8(object, frame.slot_28);
    }
    FUN_002579ec(&frame.slot_28);
    if (((GT_LOAD_P(u8, frame.slot_2c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_2c) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_2c) + (-0xc), frame.slot_30);
    }
    FUN_4202_002579ec(&frame.slot_24);
  }
  return;
}
