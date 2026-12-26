/* GT PSP EBOOT 0x001ea95c - leaf helper */
#include "b07_proj_r2_02.h"
u32 fn_str_mgraphface_001ea95c(u32 *object, u32 value2, s32 value3, Arg3Object_0e4d6a *object4)
{
  Frame_001ea95c frame;
  s32 word;
  LocalView_b07_proj_r2_02_001ea95c_ptr *object_ptr;
  float value_f;
  u32 result;
  (void) value2;
  if (value3 < 1)
  {
    FUN_001ea140(&frame.slot_1c, value2);
    if (GT_LOAD_P(LocalView_b07_proj_r2_02_NestedView_001ea95c_1, frame.slot_1c) == 0)
    {
      FUN_00257b7c(gen_str_004a3eb4);
      value_f = GenBitsF32((u32) 0);
    }
    else
    {
      value_f = GT_LOAD_P(LocalView_b07_proj_r2_02_NestedView_001ea95c_1, frame.slot_1c)->f32_258;
    }
    FUN_00281b1c(frame.slot_18, gt_fpu_trunc_w(value_f));
    if (object != frame.slot_18)
    {
      FUN_8cdc_00257ad8(object, frame.slot_18[0]);
    }
    FUN_002579ec(frame.slot_18);
    return FUN_002579ec(&frame.slot_1c);
  }
  else
  {
    FUN_001ea140(&frame.slot_20, value2);
    if (GT_LOAD_P(LocalView_b07_proj_r2_02_NestedView_001ea95c_2, frame.slot_20) == 0)
    {
      FUN_00257b7c(gen_str_004a3eb4);
      object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_02_001ea95c_ptr, object4->ptr_0);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_b07_proj_r2_02_001ea95c_ptr, object4->ptr_0);
    }
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a3e0c);
      word = 0;
    }
    else
    {
      word = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_001ea95c_ptr, object_ptr->ptr_0);
    }
    result = gt_fpu_bits(GT_LOAD_FN(Vcall_001ea95c_1, GT_LOAD_P(Vtable_001ea95c_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr));
    GT_LOAD_P(LocalView_b07_proj_r2_02_NestedView_001ea95c_2, frame.slot_20)->u32_258 = result;
    return FUN_002579ec(&frame.slot_20);
  }
}
