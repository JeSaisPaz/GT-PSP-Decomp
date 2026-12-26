/* GT PSP EBOOT 0x001ac6b0 - leaf helper */
#include "p2r8_b06_00.h"
void p2r8_p2r8_b06_00_001ac6b0(Arg0Object_4a082b *value)
{
  Frame_001ac6b0 frame;
  LocalView_p2r8_b06_00_001ac6b0_tmp *object_ptr;
  LocalView_p2r8_b06_00_001ac6b0_tmp *item_ptr;
  LocalView_p2r8_b06_00_001ac6b0_ptr *node_ptr;
  void *aux_ptr;
  void *temp_ptr;
  u32 result;
  s32 state;
  state = FUN_0033053c(gen_arru8_004f0a04);
  if (state == 0)
  {
    return;
  }
  object_ptr = FUN_91c7_001a65a0(value);
  if (object_ptr != 0)
  {
    FUN_00257a08(object_ptr);
  }
  item_ptr = FUN_001a65fc(value);
  if (item_ptr != 0)
  {
    FUN_00257a08(item_ptr);
  }
  temp_ptr = 0;
  if ((object_ptr != 0) && ((temp_ptr = object_ptr, object_ptr->s32_4 == 0)))
  {
    temp_ptr = 0;
  }
  aux_ptr = 0;
  if ((item_ptr != 0) && ((aux_ptr = item_ptr, item_ptr->s32_4 == 0)))
  {
    aux_ptr = 0;
  }
  if (temp_ptr != aux_ptr)
  {
    if ((object_ptr != 0) && (object_ptr->s32_4 != 0))
    {
      result = value->u32_14;
      temp_ptr = object_ptr;
      if (object_ptr->s32_4 == 0)
      {
        temp_ptr = 0;
      }
      node_ptr = FUN_00257c20(0x24, 4);
      FUN_00161984(node_ptr, value, temp_ptr);
      GT_STORE_P(node_ptr->ptr_0 , (void *) gen_tbl_004c59b8);
      GT_STORE_P(frame.slot_2c , node_ptr);
      thunk_FUN_00257ab8(frame.slot_24, &frame.slot_2c);
      FUN_3d38_0017383c(result, frame.slot_24);
      FUN_002579ec(frame.slot_24);
    }
    temp_ptr = 0;
    if ((item_ptr != 0) && ((temp_ptr = item_ptr, item_ptr->s32_4 == 0)))
    {
      temp_ptr = 0;
    }
    FUN_001ac5f8(value, temp_ptr);
    if (item_ptr == 0)
      goto label_1;
    if (item_ptr->s32_4 != 0)
    {
      result = value->u32_14;
      temp_ptr = item_ptr;
      if (item_ptr->s32_4 == 0)
      {
        temp_ptr = 0;
      }
      node_ptr = FUN_00257c20(0x24, 4);
      FUN_00161984(node_ptr, value, temp_ptr);
      GT_STORE_P(node_ptr->ptr_0 , (void *) gen_tbl_004c36d8);
      GT_STORE_P(frame.slot_30 , node_ptr);
      thunk_FUN_00257ab8(frame.slot_28, &frame.slot_30);
      FUN_3d38_0017383c(result, frame.slot_28);
      FUN_002579ec(frame.slot_28);
    }
  }
  if (item_ptr != 0)
  {
    FUN_00257930(item_ptr);
  }
  label_1:
  if (object_ptr != 0)
  {
    FUN_00257930(object_ptr);
  }

  FUN_0033057c(gen_arru8_004f0a04);
  return;
}
