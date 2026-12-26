/* GT PSP EBOOT 0x001c2cb0 - leaf helper */
#include "b07_proj_r2_00.h"
void fn_str_mmanager_001c2cb0(u32 *object, u32 value2, s32 value3, Arg3Object_fa31b3 *object4)
{
  Frame_001c2cb0 frame;
  u8 result;
  s32 word;
  LocalView_b07_proj_r2_00_001c2cb0_ptr *object_ptr;
  (void) value2;
  if (value3 == 0)
  {
    FUN_70d5_001c1850(&frame.slot_1c, value2);
    if (GT_LOAD_P(LocalView_b07_proj_r2_00_NestedView_001c2cb0_1, frame.slot_1c) == 0)
    {
      FUN_00257b7c(gen_str_004a23a0);
      result = 0x4e;
    }
    else
    {
      result = GT_LOAD_P(LocalView_b07_proj_r2_00_NestedView_001c2cb0_1, frame.slot_1c)->u8_44;
    }
    FUN_e98c_00293a6c(frame.slot_18, result);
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
    if (GT_LOAD_P(LocalView_b07_proj_r2_00_NestedView_001c2cb0_1, frame.slot_20) == 0)
    {
      FUN_00257b7c(gen_str_004a23a0);
      object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_00_001c2cb0_ptr, object4->ptr_0);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_00_001c2cb0_ptr, object4->ptr_0);
    }
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a2304);
      word = 0;
    }
    else
    {
      word = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_001c2cb0_ptr, object_ptr->ptr_0);
    }
    result = GT_LOAD_FN(Vcall_001c2cb0_1, GT_LOAD_P(Vtable_001c2cb0_ptr, object_ptr->ptr_0)->ptr_30)(object_ptr);
    GT_LOAD_P(LocalView_b07_proj_r2_00_NestedView_001c2cb0_1, frame.slot_20)->u8_44 = result;
    FUN_002579ec(&frame.slot_20);
  }
  return;
}
