/* GT PSP EBOOT 0x001ffffc - leaf helper */
#include "b07_proj_04.h"
u32 fn_str_mcolorobject_001ffffc(u32 value, u32 value2, s32 value3, Arg3Object_8c94c9 *object4)
{
  Frame_001ffffc frame;
  s32 word;
  LocalView_b07_proj_04_001ffffc_ptr *object_ptr;
  u32 result;
  u32 call_result;
  u32 out_value;
  u32 status_value;
  (void) value;
  out_value = 0x3f800000;
  if (0 < value3)
  {
    object_ptr = GT_LOAD_P(LocalView_b07_proj_04_001ffffc_ptr, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a4d38);
      word = 0;
    }
    else
    {
      (void) word;
    }
    out_value = gt_fpu_bits(GT_LOAD_FN(Vcall_001ffffc_1, GT_LOAD_P(Vtable_001ffffc_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr));
  }
  status_value = 0x3f800000;
  if (1 < value3)
  {
    object_ptr = GT_LOAD_P(LocalView_b07_proj_04_001ffffc_ptr, object4->ptr_4);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a4d38);
      word = 0;
    }
    else
    {
      (void) word;
    }
    status_value = gt_fpu_bits(GT_LOAD_FN(Vcall_001ffffc_1, GT_LOAD_P(Vtable_001ffffc_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr));
  }
  result = 0x3f800000;
  if (2 < value3)
  {
    object_ptr = GT_LOAD_P(LocalView_b07_proj_04_001ffffc_ptr, object4->ptr_8);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a4d38);
      word = 0;
    }
    else
    {
      (void) word;
    }
    result = gt_fpu_bits(GT_LOAD_FN(Vcall_001ffffc_1, GT_LOAD_P(Vtable_001ffffc_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr));
  }
  call_result = 0x3f800000;
  if (3 < value3)
  {
    object_ptr = GT_LOAD_P(LocalView_b07_proj_04_001ffffc_ptr, object4->ptr_c);
    if (object_ptr == 0)
    {
      FUN_70d5_00257b7c(gen_str_004a4d38, value2);
      word = 0;
    }
    else
    {
      (void) word;
    }
    call_result = gt_fpu_bits(GT_LOAD_FN(Vcall_001ffffc_1, GT_LOAD_P(Vtable_001ffffc_ptr, object_ptr->ptr_0)->ptr_54)(object_ptr));
  }
  FUN_001ffe58(frame.slot_60, value2);
  if (GT_LOAD_P(LocalView_b07_proj_04_NestedView_001ffffc_1, frame.slot_60[0]) == 0)
  {
    FUN_00257b7c(gen_str_004a4d40);
  }
  frame.slot_40 = 0xffffffff;
  frame.slot_50 = out_value;
  frame.slot_4c = status_value;
  frame.slot_48 = result;
  frame.slot_44 = call_result;
  if (((void *) (((u8 *) GT_LOAD_P(LocalView_b07_proj_04_NestedView_001ffffc_1, frame.slot_60[0])) + 0x20)) != (&frame.slot_50))
  {
    FUN_001601c4((LocalView_b07_proj_04_NestedView_001ffffc_1 *) (((u8 *) GT_LOAD_P(LocalView_b07_proj_04_NestedView_001ffffc_1, frame.slot_60[0])) + 0x20), &frame.slot_50);
    GT_LOAD_P(LocalView_b07_proj_04_NestedView_001ffffc_1, frame.slot_60[0])->u32_30 = frame.slot_40;
  }
  return FUN_002579ec(frame.slot_60);
}
