/* GT PSP EBOOT 0x0020abf4 - leaf helper */
#include "p2_b08_00.h"
void fn_str_madjustment_0020abf4(u32 value, u32 value2, s32 value3, Arg3Object_d1894e *object4)
{
  Frame_0020abf4 frame;
  s32 word;
  LocalView_p2_b08_00_0020abf4_ptr *object_ptr;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  (void) value;
  (void) value2;
  if (value3 == 3)
  {
    FUN_0020abb4(gt_u32_from_ptr(frame.slot_3c), value2);
    if (frame.slot_3c[0] == 0)
    {
      FUN_00257b7c(gen_str_004a55e0);
      object_ptr = GT_LOAD_P(LocalView_p2_b08_00_0020abf4_ptr, object4->ptr_0);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b08_00_0020abf4_ptr, object4->ptr_0);
    }
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a5594);
      word = 0;
    }
    else
    {
      word = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_0020abf4_ptr, object_ptr->ptr_0);
    }
    value_f = GT_LOAD_FN(Vcall_0020abf4_1, GT_LOAD_P(Vtable_0020abf4_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr);
    object_ptr = GT_LOAD_P(LocalView_p2_b08_00_0020abf4_ptr, object4->ptr_4);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a5594);
    }
    scale_f = GT_LOAD_FN(Vcall_0020abf4_1, GT_LOAD_P(Vtable_0020abf4_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr);
    object_ptr = GT_LOAD_P(LocalView_p2_b08_00_0020abf4_ptr, object4->ptr_8);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a5594);
    }
    ratio_f = GT_LOAD_FN(Vcall_0020abf4_1, GT_LOAD_P(Vtable_0020abf4_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr);
    FUN_0020a918(value_f, scale_f, ratio_f, 0, frame.slot_3c[0]);
    FUN_4202_002579ec(frame.slot_3c);
  }
  else
    if (value3 == 4)
  {
    FUN_0020abb4(gt_u32_from_ptr(&frame.slot_40), value2);
    if (frame.slot_40 == 0)
    {
      FUN_00257b7c(gen_str_004a55e0);
      object_ptr = GT_LOAD_P(LocalView_p2_b08_00_0020abf4_ptr, object4->ptr_0);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b08_00_0020abf4_ptr, object4->ptr_0);
    }
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a5594);
      word = 0;
    }
    else
    {
      word = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_0020abf4_ptr, object_ptr->ptr_0);
    }
    value_f = GT_LOAD_FN(Vcall_0020abf4_1, GT_LOAD_P(Vtable_0020abf4_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr);
    object_ptr = GT_LOAD_P(LocalView_p2_b08_00_0020abf4_ptr, object4->ptr_4);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a5594);
    }
    scale_f = GT_LOAD_FN(Vcall_0020abf4_1, GT_LOAD_P(Vtable_0020abf4_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr);
    object_ptr = GT_LOAD_P(LocalView_p2_b08_00_0020abf4_ptr, object4->ptr_8);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a5594);
    }
    ratio_f = GT_LOAD_FN(Vcall_0020abf4_1, GT_LOAD_P(Vtable_0020abf4_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr);
    object_ptr = GT_LOAD_P(LocalView_p2_b08_00_0020abf4_ptr, object4->ptr_c);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a5594);
    }
    factor_f = GT_LOAD_FN(Vcall_0020abf4_1, GT_LOAD_P(Vtable_0020abf4_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr);
    FUN_f162_0020a918(value_f, scale_f, ratio_f, factor_f, frame.slot_40);
    FUN_4202_002579ec(&frame.slot_40);
  }
  return;
}
