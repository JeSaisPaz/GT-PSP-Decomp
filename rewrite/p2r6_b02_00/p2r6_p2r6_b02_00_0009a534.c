/* GT PSP EBOOT 0x0009a534 - leaf helper */
#include "p2r6_b02_00.h"
void p2r6_p2r6_b02_00_0009a534(VtableObject_p2r6_b02_00_004be6b4 *value, VtableObject_p2r6_b02_00_004be6b4 *value2)
{
  Frame_0009a534 frame;
  u32 *aux_ptr;
  u32 word;
  u32 data_word;
  VtableObject_p2r6_b02_00_004be6b4 *object_ptr;
  void *temp_ptr;
  u8 *call_ptr;
  u8 *data_ptr;
  u8 *work_ptr;
  VtableObject_p2r6_b02_00_004be6b4 *item_ptr;
  VtableObject_p2r6_b02_00_004be6b4 *node_ptr;
  u32 field_value;
  u32 raw_word;
  FUN_00318218(((void *) value) + 0x4c, value2->u32_10);
  object_ptr = 0;
  if ((-1) < value->s32_54)
  {
    object_ptr = (VtableObject_p2r6_b02_00_004be6b4 *) (((u8 *) (((void *) value) + (value->s32_54 * 0xad8))) + 0x60);
  }
  temp_ptr = 0;
  if ((-1) < value->s32_58)
  {
    temp_ptr = ((u8 *) (((void *) value) + (value->s32_58 * 0xad8))) + 0x60;
  }
  FUN_0009cbd8(value2->f32_20, &frame.slot_100, object_ptr, temp_ptr);
  value->u32_36a0 = frame.slot_f8;
  object_ptr = ((void *) value) + 0x36b0;
  value->u32_36a4 = frame.slot_f4;
  value->f32_36a8 = GenBitsF32((u32) frame.slot_f0);
  value->f32_36ac = GenBitsF32((u32) frame.slot_ec);
  item_ptr = (void *) frame.slot_e8;
  call_ptr = frame.slot_cc;
  do
  {
    data_word = item_ptr->u32_18;
    word = item_ptr->u32_8;
    raw_word = item_ptr->u32_c;
    field_value = item_ptr->u32_10;
    work_ptr = call_ptr + 0x1c;
    object_ptr->u32_4 = item_ptr->u32_4;
    object_ptr->u32_8 = word;
    object_ptr->u32_c = raw_word;
    object_ptr->u32_10 = field_value;
    object_ptr->u32_18 = data_word;
    object_ptr = ((void *) object_ptr) + 0x1c;
    item_ptr = (void *) call_ptr;
    call_ptr = work_ptr;
  }
  while (work_ptr != frame.slot_5c);
  work_ptr = frame.slot_78;
  value = ((void *) value) + 0x3720;
  item_ptr = (void *) work_ptr;
  call_ptr = frame.slot_64;
  do
  {
    data_word = item_ptr->u32_10;
    word = item_ptr->u32_8;
    field_value = item_ptr->u32_c;
    data_ptr = call_ptr + 0x14;
    value->u32_4 = item_ptr->u32_4;
    value->u32_8 = word;
    value->u32_c = field_value;
    value->u32_10 = data_word;
    value = (VtableObject_p2r6_b02_00_004be6b4 *) (((u8 *) value) + 0x14);
    item_ptr = (void *) call_ptr;
    call_ptr = data_ptr;
  }
  while (data_ptr != (frame.slot_a + (-10)));
  GT_STORE_P(frame.slot_100 , (void *) gen_tbl_004be590);
  node_ptr = (void *) frame.slot_3c;
  item_ptr = (void *) frame.slot_28;
  GT_STORE_P(frame.slot_fc , (void *) gen_tbl_004be6b4);
  do
  {
    (void) aux_ptr;
    item_ptr = (VtableObject_p2r6_b02_00_004be6b4 *) (((u8 *) item_ptr) + (-0x14));
    node_ptr = (VtableObject_p2r6_b02_00_004be6b4 *) (((u8 *) node_ptr) + (-20));
    GT_LOAD_FN(Vcall_0009a534_1, GT_LOAD_P(Vtable_0009a534_ptr6, node_ptr->ptr_0)->ptr_0)(item_ptr);
  }
  while (((void *) item_ptr) != work_ptr);
  node_ptr = (void *) frame.slot_94;
  do
  {
    (void) aux_ptr;
    work_ptr = work_ptr + (-0x1c);
    node_ptr = (VtableObject_p2r6_b02_00_004be6b4 *) (((u8 *) node_ptr) + (-28));
    GT_LOAD_FN(Vcall_0009a534_1, GT_LOAD_P(Vtable_0009a534_ptr6, node_ptr->ptr_0)->ptr_0)(work_ptr);
  }
  while (work_ptr != frame.slot_e8);
  return;
}
