/* GT PSP EBOOT 0x0017437c - leaf helper */
#include "b05_ui_01.h"
#include "../include/gt_fpu.h"
u32 fn_str_mupdatecontext_0017437c(u32 value, u32 value2, s32 value3, Arg3Object_db2b96 *object4)
{
  Frame_0017437c frame;
  s32 word;
  LocalView_b05_ui_01_0017437c_ptr *object_ptr;
  u32 result;
  u32 call_result;
  u32 out_value;
  u32 status_value;
  (void) value;
  result = 0;
  if (0 < value3)
  {
    object_ptr = GT_LOAD_P(LocalView_b05_ui_01_0017437c_ptr, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049ef84);
      word = 0;
    }
    else
    {
      (void) word;
    }
    result = GT_LOAD_FN(Vcall_0017437c_1, GT_LOAD_P(Vtable_0017437c_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
  }
  status_value = 0x3f800000;
  if (1 < value3)
  {
    object_ptr = GT_LOAD_P(LocalView_b05_ui_01_0017437c_ptr, object4->ptr_4);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049ef84);
      word = 0;
    }
    else
    {
      (void) word;
    }
    status_value = gt_fpu_bits(GT_LOAD_FN(Vcall_0017437c_1_f, GT_LOAD_P(Vtable_0017437c_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr));
  }
  call_result = 0x3f800000;
  if (2 < value3)
  {
    object_ptr = GT_LOAD_P(LocalView_b05_ui_01_0017437c_ptr, object4->ptr_8);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049ef84);
      word = 0;
    }
    else
    {
      (void) word;
    }
    call_result = gt_fpu_bits(GT_LOAD_FN(Vcall_0017437c_1_f, GT_LOAD_P(Vtable_0017437c_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr));
  }
  out_value = 0x3f800000;
  if (3 < value3)
  {
    object_ptr = GT_LOAD_P(LocalView_b05_ui_01_0017437c_ptr, object4->ptr_c);
    if (object_ptr == 0)
    {
      FUN_70d5_00257b7c(gen_str_0049ef84, value2);
      word = 0;
    }
    else
    {
      (void) word;
    }
    out_value = gt_fpu_bits(GT_LOAD_FN(Vcall_0017437c_1_f, GT_LOAD_P(Vtable_0017437c_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr));
  }
  FUN_70d5_00174000(frame.slot_40, value2);
  if (GT_LOAD_P(LocalView_b05_ui_01_NestedView_0017437c_1, frame.slot_40[0]) == 0)
  {
    FUN_00257b7c(gen_str_0049ef94);
    word = 0;
  }
  else
  {
    word = GT_LOAD_P(LocalView_b05_ui_01_NestedView_0017437c_1, frame.slot_40[0])->u32_0;
  }
  object_ptr = (void *) GT_LOAD_P(LocalView_b05_ui_01_NestedView_0017437c_1, frame.slot_40[0]);
  GT_LOAD_FN(Vcall_0017437c_2, GT_LOAD_P(Vtable_0017437c_ptr, object_ptr->ptr_0)->ptr_138)(gt_fpu_from_bits(status_value), gt_fpu_from_bits(call_result), gt_fpu_from_bits(out_value), GT_LOAD_P(LocalView_b05_ui_01_NestedView_0017437c_1, frame.slot_40[0]), result);
  return FUN_002579ec(frame.slot_40);
}
