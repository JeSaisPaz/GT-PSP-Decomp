/* GT PSP EBOOT 0x00273940 - leaf helper */
#include "p2_b09_00.h"
void gen_p2_b09_00_00273940(u32 value, void *value2, s32 value3, Arg3Object_67cadb *object4)
{
  Frame_00273940 frame;
  u32 result;
  u32 call_result;
  s32 word;
  u32 out_value;
  LocalView_p2_b09_00_00273940_obj2 *object_ptr;
  FnPtr_00273940_ptr2 data_word;
  Vtable_00273940_ptr *item_ptr;
  (void) value;
  if (value3 == 1)
  {
    thunk_FUN_c561_00272abc(gt_u32_from_ptr(frame.slot_28), value2);
    if (GT_LOAD_P(LocalView_p2_b09_00_NestedView_00273940_1, frame.slot_28[0]) == 0)
    {
      FUN_00257b7c(gen_str_004ace38);
      word = 0;
    }
    item_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(void, frame.slot_28[0]))[0]);
    object_ptr = GT_LOAD_P(LocalView_p2_b09_00_00273940_obj2, object4->ptr_0);
    data_word = GT_LOAD_FN(FnPtr_00273940_ptr2, item_ptr->ptr_e0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ace38);
    }
    result = GT_LOAD_FN(Vcall_00273940_1, GT_LOAD_P(Vtable_00273940_ptr, object_ptr->ptr_0)->ptr_dc)(object_ptr, 0);
    object_ptr = GT_LOAD_P(LocalView_p2_b09_00_00273940_obj2, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ace38);
    }
    call_result = GT_LOAD_FN(Vcall_00273940_2, GT_LOAD_P(Vtable_00273940_ptr, object_ptr->ptr_0)->ptr_d8)(object_ptr);
    (*data_word)(GT_LOAD_P(LocalView_p2_b09_00_NestedView_00273940_1, frame.slot_28[0]), 0, result, call_result);
    FUN_002579ec(frame.slot_28);
  }
  else
    if (value3 == 2)
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b09_00_00273940_obj2, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ace38);
      word = 0;
    }
    item_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) object_ptr)[0]);
    result = GT_LOAD_FN(Vcall_00273940_2, item_ptr->ptr_3c)(object_ptr);
    thunk_FUN_422e_00272abc(&frame.slot_2c, value2);
    if (GT_LOAD_P(LocalView_p2_b09_00_00273940_obj2, frame.slot_2c) == 0)
    {
      FUN_00257b7c(gen_str_004ace38);
    }
    item_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(LocalView_p2_b09_00_00273940_obj2, frame.slot_2c)))[0]);
    object_ptr = GT_LOAD_P(LocalView_p2_b09_00_00273940_obj2, object4->ptr_4);
    data_word = GT_LOAD_FN(FnPtr_00273940_ptr2, item_ptr->ptr_e0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ace38);
    }
    call_result = GT_LOAD_FN(Vcall_00273940_1, GT_LOAD_P(Vtable_00273940_ptr, object_ptr->ptr_0)->ptr_dc)(object_ptr, 0);
    object_ptr = GT_LOAD_P(LocalView_p2_b09_00_00273940_obj2, object4->ptr_4);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ace38);
    }
    out_value = GT_LOAD_FN(Vcall_00273940_2, GT_LOAD_P(Vtable_00273940_ptr, object_ptr->ptr_0)->ptr_d8)(object_ptr);
    (*data_word)(GT_LOAD_P(LocalView_p2_b09_00_00273940_obj2, frame.slot_2c), result, call_result, out_value);
    FUN_002579ec(&frame.slot_2c);
  }
  else
    if (value3 == 3)
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b09_00_00273940_obj2, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ace38);
      word = 0;
    }
    item_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) object_ptr)[0]);
    result = GT_LOAD_FN(Vcall_00273940_2, item_ptr->ptr_3c)(object_ptr);
    object_ptr = GT_LOAD_P(LocalView_p2_b09_00_00273940_obj2, object4->ptr_8);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ace38);
    }
    call_result = GT_LOAD_FN(Vcall_00273940_2, GT_LOAD_P(Vtable_00273940_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
    thunk_FUN_422e_00272abc(&frame.slot_30, value2);
    if (GT_LOAD_P(LocalView_p2_b09_00_00273940_obj1, frame.slot_30) == 0)
    {
      FUN_00257b7c(gen_str_004ace38);
      object_ptr = GT_LOAD_P(LocalView_p2_b09_00_00273940_obj2, object4->ptr_4);
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b09_00_00273940_obj2, object4->ptr_4);
    }
    data_word = GT_LOAD_FN(FnPtr_00273940_ptr2, GT_LOAD_P(Vtable_00273940_obj1, GT_LOAD_P(LocalView_p2_b09_00_00273940_obj1, frame.slot_30)->ptr_0)->ptr_e0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ace38);
    }
    out_value = GT_LOAD_FN(Vcall_00273940_1, GT_LOAD_P(Vtable_00273940_ptr, object_ptr->ptr_0)->ptr_dc)(object_ptr, 0);
    (*data_word)(GT_LOAD_P(LocalView_p2_b09_00_00273940_obj1, frame.slot_30), result, out_value, call_result);
    FUN_002579ec(&frame.slot_30);
  }
  return;
}
