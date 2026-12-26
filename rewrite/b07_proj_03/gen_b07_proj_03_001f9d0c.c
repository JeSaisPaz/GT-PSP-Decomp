/* GT PSP EBOOT 0x001f9d0c - leaf helper */
#include "b07_proj_03.h"
void gen_b07_proj_03_001f9d0c(u32 *object, u32 value2, s32 value3, Arg3Object_44a33d *object4)
{
  Frame_001f9d0c frame;
  u32 result;
  s32 word;
  LocalView_b07_proj_03_001f9d0c_ptr *object_ptr;
  (void) value2;
  if (value3 == 0)
  {
    FUN_70d5_001f9b7c(&frame.slot_1c, value2);
    if (GT_LOAD_P(LocalView_b07_proj_03_NestedView_001f9d0c_1, frame.slot_1c) == 0)
    {
      FUN_00257b7c(gen_str_004a4818);
      result = 0;
    }
    else
    {
      result = GT_LOAD_P(LocalView_b07_proj_03_NestedView_001f9d0c_1, frame.slot_1c)->u32_18;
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
    FUN_70d5_001f9b7c(&frame.slot_20, value2);
    if (GT_LOAD_P(LocalView_b07_proj_03_NestedView_001f9d0c_1, frame.slot_20) == 0)
    {
      FUN_00257b7c(gen_str_004a4818);
      object_ptr = GT_LOAD_P(LocalView_b07_proj_03_001f9d0c_ptr, object4->ptr_0);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_b07_proj_03_001f9d0c_ptr, object4->ptr_0);
    }
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a47b8);
      word = 0;
    }
    else
    {
      word = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_001f9d0c_ptr, object_ptr->ptr_0);
    }
    result = GT_LOAD_FN(Vcall_001f9d0c_1, GT_LOAD_P(Vtable_001f9d0c_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
    GT_LOAD_P(LocalView_b07_proj_03_NestedView_001f9d0c_1, frame.slot_20)->u32_18 = result;
    FUN_002579ec(&frame.slot_20);
  }
  return;
}
