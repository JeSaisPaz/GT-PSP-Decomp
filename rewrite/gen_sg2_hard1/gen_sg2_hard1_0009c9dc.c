/* GT PSP EBOOT 0x0009c9dc - leaf helper */
#include "gen_sg2_hard1.h"
void gen_sg2_hard1_0009c9dc(float fvalue, VtableObject_sg2_hard1_004be6b4 *object2, s32 value3, s32 value4)
{
  Frame_0009c9dc frame;
  VtableObject_sg2_hard1_004be6b4 *object_ptr;
  s32 state;
  s32 status;
  s32 offset;
  s32 word;
  s32 delta;
  VtableObject_sg2_hard1_004be6b4 *item_ptr;
  s32 distance;
  float value_f;
  value_f = GenSubF(1.0f, fvalue);
  offset = value3;
  if (value3 == 0)
  {
    offset = value4;
  }
  if (value4 == 0)
  {
    value4 = value3;
  }
  delta = 3;
  GT_STORE_P(object2->ptr_0 , gen_tbl_004be590);
  GT_STORE_P(object2->ptr_4 , gen_tbl_004be6b4);
  object_ptr = ((void *) object2) + 0x18;
  object2->u32_c = value4;
  object2->u32_8 = offset;
  object2->f32_10 = value_f;
  object2->f32_14 = fvalue;
  do
  {
    delta = delta + (-1);
    GT_STORE_P(object_ptr->ptr_0 , gen_tbl_004bec68);
    GT_STORE_P(object_ptr->ptr_14 , (void *) gen_tbl_004c0110);
    object_ptr->u32_18 = 0;
    object_ptr = ((void *) object_ptr) + 0x1c;
  }
  while (delta != (-1));
  object_ptr = ((void *) object2) + 0x88;
  offset = 3;
  do
  {
    offset = offset + (-1);
    GT_STORE_P(object_ptr->ptr_0 , gen_tbl_004bf630);
    object_ptr = (void *) (&object_ptr->ptr_14);
  }
  while (offset != (-1));
  distance = 0;
  delta = 0x450;
  item_ptr = ((void *) object2) + 0x88;
  offset = 0x170;
  object_ptr = ((void *) object2) + 0x18;
  do
  {
    FUN_000a4b14(fvalue, &frame.slot_5c, (object2->u32_8 + offset) + 8, (object2->u32_c + offset) + 8);
    distance = distance + 1;
    object_ptr->u32_4 = frame.slot_58;
    object_ptr->u32_c = frame.slot_50;
    offset = offset + 0xb8;
    object_ptr->u32_8 = frame.slot_54;
    object_ptr->u32_10 = frame.slot_4c;
    object_ptr->u32_18 = frame.slot_44;
    object_ptr = (VtableObject_sg2_hard1_004be6b4 *) (((u8 *) object_ptr) + 28);
    GT_STORE_P(frame.slot_48 , gen_tbl_004be760);
    status = (object2->u32_8 + delta) + 8;
    state = (object2->u32_c + delta) + 8;
    word = status;
    if (status == 0)
    {
      word = state;
    }
    if (state != 0)
    {
      status = state;
    }
    item_ptr->u32_4 = word;
    delta = delta + 0x24;
    item_ptr->u32_8 = status;
    GT_STORE_P(frame.slot_5c , gen_tbl_004bb428);
    item_ptr->f32_c = value_f;
    item_ptr->f32_10 = fvalue;
    item_ptr = (VtableObject_sg2_hard1_004be6b4 *) (((u8 *) item_ptr) + 20);
  }
  while (distance != 4);
  return;
}
