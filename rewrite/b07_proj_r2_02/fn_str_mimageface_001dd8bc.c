/* GT PSP EBOOT 0x001dd8bc - leaf helper */
#include "b07_proj_r2_02.h"
void fn_str_mimageface_001dd8bc(u32 *object, u32 value2, s32 value3, Arg3Object_e9165a *object4)
{
  Frame_001dd8bc frame;
  s32 word;
  u32 result;
  LocalView_b07_proj_r2_02_001dd8bc_ptr *object_ptr;
  (void) value2;
  if (value3 == 0)
  {
    FUN_70d5_001dd104(&frame.slot_1c, value2);
    if (GT_LOAD_P(LocalView_b07_proj_r2_02_NestedView_001dd8bc_1, frame.slot_1c) == 0)
    {
      FUN_00257b7c(gen_str_004a37a4);
      result = 0x8c6d8598;
    }
    else
    {
      result = GT_LOAD_P(LocalView_b07_proj_r2_02_NestedView_001dd8bc_1, frame.slot_1c)->u32_1b0;
    }
    FUN_e98c_00293a6c(frame.slot_18, (result & 0xf) >> 3);
    if (object != frame.slot_18)
    {
      FUN_8cdc_00257ad8(object, frame.slot_18[0]);
    }
    FUN_002579ec(frame.slot_18);
    FUN_002579ec(&frame.slot_1c);
  }
  else
    if (0 < value3)
  {
    FUN_70d5_001dd104(&frame.slot_20, value2);
    if (GT_LOAD_P(LocalView_b07_proj_r2_02_NestedView_001dd8bc_1, frame.slot_20) == 0)
    {
      FUN_00257b7c(gen_str_004a37a4);
      object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_02_001dd8bc_ptr, object4->ptr_0);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_02_001dd8bc_ptr, object4->ptr_0);
    }
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a3770);
      word = 0;
    }
    else
    {
      word = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_001dd8bc_ptr, object_ptr->ptr_0);
    }
    result = GT_LOAD_FN(Vcall_001dd8bc_1, GT_LOAD_P(Vtable_001dd8bc_ptr, object_ptr->ptr_0)->ptr_30)(object_ptr);
    GT_LOAD_P(LocalView_b07_proj_r2_02_NestedView_001dd8bc_1, frame.slot_20)->u32_1b0 = (GT_LOAD_P(LocalView_b07_proj_r2_02_NestedView_001dd8bc_1, frame.slot_20)->u32_1b0 & 0xfffffff7) | ((result & 1) << 3);
    FUN_002579ec(&frame.slot_20);
  }
  return;
}
