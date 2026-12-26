/* GT PSP EBOOT 0x00291220 - leaf helper */
#include "p2_b10_00.h"
u32 fn_str_hbytedata_00291220(Arg0Object_8300f4 *object, u8 *object2, u32 value3, Arg3Object_0a7a30 *object4)
{
  Frame_00291220 frame;
  s32 offset;
  s32 delta;
  u32 result;
  s32 word;
  LocalView_p2_b10_00_00291220_ptr *object_ptr;
  FnPtr_00291220_ptr2 value;
  LocalView_p2_b10_00_00291220_ptr3 *item_ptr;
  u32 call_result;
  (void) value3;
  offset = GT_LOAD_FN(Vcall_00291220_2, GT_LOAD_P(Vtable_00291220_object, object->ptr_0)->ptr_d8)(object);
  object_ptr = (void *) GT_LOAD_P(LocalView_p2_b10_00_00291220_ptr3, object4->ptr_0);
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_004ae11c);
  }
  delta = GT_LOAD_FN(Vcall_00291220_1, GT_LOAD_P(Vtable_00291220_ptr, object_ptr->ptr_0)->ptr_d8)(object_ptr);
  FUN_002911b8(frame.slot_30, offset + delta);
  object_ptr = GT_LOAD_P(LocalView_p2_b10_00_00291220_ptr, frame.slot_30[0]);
  if (GT_LOAD_P(LocalView_p2_b10_00_00291220_ptr, frame.slot_30[0]) == 0)
  {
    FUN_00257b7c(gen_str_004ae180);
    word = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_00291220_object, object->ptr_0);
  }
  else
  {
    word = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_00291220_object, object->ptr_0);
  }
  value = GT_LOAD_FN(FnPtr_00291220_ptr2, GT_LOAD_P(Vtable_00291220_ptr, object_ptr->ptr_0)->ptr_e0);
  result = GT_LOAD_FN(Vcall_00291220_3, GT_LOAD_P(Vtable_00291220_object, object->ptr_0)->ptr_dc)(object, 0);
  (*value)(object_ptr, 0, result, offset);
  object_ptr = GT_LOAD_P(LocalView_p2_b10_00_00291220_ptr, frame.slot_30[0]);
  if (GT_LOAD_P(LocalView_p2_b10_00_00291220_ptr, frame.slot_30[0]) == 0)
  {
    FUN_00257b7c(gen_str_004ae180);
    word = 0;
  }
  else
  {
    word = GT_LOAD_P(LocalView_p2_b10_00_00291220_ptr, frame.slot_30[0])->u32_0;
  }
  item_ptr = GT_LOAD_P(LocalView_p2_b10_00_00291220_ptr3, object4->ptr_0);
  value = GT_LOAD_FN(FnPtr_00291220_ptr2, GT_LOAD_P(Vtable_00291220_object, object->ptr_0)->ptr_e0);
  if (item_ptr == 0)
  {
    FUN_00257b7c(gen_str_004ae11c);
  }
  call_result = GT_LOAD_FN(Vcall_00291220_3, GT_LOAD_P(Vtable_00291220_ptr3, item_ptr->ptr_0)->ptr_dc)(item_ptr, 0);
  (*value)(object_ptr, offset, call_result, delta);
  if (((void *) object2) != frame.slot_30)
  {
    FUN_6c6e_00257ad8(object2, GT_LOAD_P(LocalView_p2_b10_00_00291220_ptr, frame.slot_30[0]));
  }
  return FUN_002579ec(frame.slot_30);
}
