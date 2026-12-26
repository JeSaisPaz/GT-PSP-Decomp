/* GT PSP EBOOT 0x001c2e98 - leaf helper */
#include "b07_proj_r2_00.h"
void fn_str_mmanager_001c2e98(u32 *object, u32 value2, s32 value3, Arg3Object_9c381f *object4)
{
  Frame_001c2e98 frame;
  s8 state;
  s32 status;
  LocalView_b07_proj_r2_00_001c2e98_ptr *object_ptr;
  (void) value2;
  if (value3 == 0)
  {
    FUN_70d5_001c1850(&frame.slot_1c, value2);
    if (GT_LOAD_P(LocalView_b07_proj_r2_00_NestedView_001c2e98_1, frame.slot_1c) == 0)
    {
      FUN_00257b7c(gen_str_004a23a0);
      state = '\x10';
    }
    else
    {
      state = GT_LOAD_P(LocalView_b07_proj_r2_00_NestedView_001c2e98_1, frame.slot_1c)->s8_46;
    }
    FUN_00281b1c(frame.slot_18, state != '\0');
    if (object != frame.slot_18)
    {
      FUN_8cdc_00257ad8(object, frame.slot_18[0]);
    }
    FUN_002579ec(frame.slot_18);
    FUN_002579ec(&frame.slot_1c);
  }
  else
    if (value3 == 1)
  {
    FUN_70d5_001c1850(&frame.slot_20, value2);
    if (GT_LOAD_P(LocalView_b07_proj_r2_00_NestedView_001c2e98_2, frame.slot_20) == 0)
    {
      FUN_00257b7c(gen_str_004a23a0);
      object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_00_001c2e98_ptr, object4->ptr_0);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_00_001c2e98_ptr, object4->ptr_0);
    }
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a2304);
      status = 0;
    }
    else
    {
      status = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_001c2e98_ptr, object_ptr->ptr_0);
    }
    status = GT_LOAD_FN(Vcall_001c2e98_1, GT_LOAD_P(Vtable_001c2e98_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
    GT_LOAD_P(LocalView_b07_proj_r2_00_NestedView_001c2e98_2, frame.slot_20)->u8_46 = status != 0;
    FUN_002579ec(&frame.slot_20);
  }
  return;
}
