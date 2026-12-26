/* GT PSP EBOOT 0x001d2284 - leaf helper */
#include "b07_proj_r2_01.h"
void fn_str_mkeyevent_001d2284(u32 *object, u32 value2, s32 value3, Arg3Object_aec5d8 *object4)
{
  Frame_001d2284 frame;
  u32 result;
  s32 word;
  LocalView_b07_proj_r2_01_001d2284_ptr *object_ptr;
  (void) value2;
  if (value3 == 0)
  {
    FUN_70d5_001d1df4(&frame.slot_1c, value2);
    if (GT_LOAD_P(LocalView_b07_proj_r2_01_NestedView_001d2284_1, frame.slot_1c) == 0)
    {
      FUN_00257b7c(gen_str_004a2e2c);
      result = 0x28;
    }
    else
    {
      result = GT_LOAD_P(LocalView_b07_proj_r2_01_NestedView_001d2284_1, frame.slot_1c)->u32_2c;
    }
    FUN_00281b1c(frame.slot_18, result);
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
    FUN_70d5_001d1df4(&frame.slot_20, value2);
    if (GT_LOAD_P(LocalView_b07_proj_r2_01_NestedView_001d2284_1, frame.slot_20) == 0)
    {
      FUN_00257b7c(gen_str_004a2e2c);
      object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_01_001d2284_ptr, object4->ptr_0);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_01_001d2284_ptr, object4->ptr_0);
    }
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a2de0);
      word = 0;
    }
    else
    {
      word = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_001d2284_ptr, object_ptr->ptr_0);
    }
    result = GT_LOAD_FN(Vcall_001d2284_1, GT_LOAD_P(Vtable_001d2284_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
    GT_LOAD_P(LocalView_b07_proj_r2_01_NestedView_001d2284_1, frame.slot_20)->u32_2c = result;
    FUN_002579ec(&frame.slot_20);
  }
  return;
}
