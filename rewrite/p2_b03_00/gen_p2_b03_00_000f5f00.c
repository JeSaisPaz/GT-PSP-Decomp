/* GT PSP EBOOT 0x000f5f00 - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000f5f00(Arg0Object_b08c8e *object)
{
  Frame_000f5f00 frame;
  s16 word;
  LocalView_p2_b03_00_000f5f00_tmp *object_ptr;
  u32 *aux_ptr;
  u32 result;
  s16 *temp_ptr;
  object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000f5f00_tmp, object->ptr_0);
  aux_ptr = GT_LOAD_P(void, object_ptr->voidptr_10);
  if (((void *) aux_ptr) != GT_LOAD_P(void, object_ptr->voidptr_14))
  {
    do
    {
      result = *aux_ptr;
      aux_ptr = (u32 *) (((u8 *) aux_ptr) + 4);
      FUN_002ffa40(GT_LOAD_P(s32, object_ptr->ptr_1c), result);
      object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000f5f00_tmp, object->ptr_0);
    }
    while (GT_LOAD_P(void, object_ptr->voidptr_14) != aux_ptr);
  }
  FUN_003b7908(&object_ptr->s32_10, object_ptr->u32_10, object_ptr->u32_14);
  object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000f5f00_tmp, object->ptr_0);
  temp_ptr = GT_LOAD_P(void, object_ptr->voidptr_4);
  if (((void *) temp_ptr) != GT_LOAD_P(void, object_ptr->voidptr_8))
  {
    do
    {
      word = *temp_ptr;
      temp_ptr = (s16 *) (((u8 *) temp_ptr) + 4);
      FUN_8cdc_002ffa04(GT_LOAD_P(s32, object_ptr->ptr_1c), (s32) word);
      object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000f5f00_tmp, object->ptr_0);
    }
    while (((void *) temp_ptr) != GT_LOAD_P(void, object_ptr->voidptr_8));
    temp_ptr = GT_LOAD_P(void, object_ptr->voidptr_4);
  }
  FUN_003b76f8(&object_ptr->s32_4, temp_ptr, GT_LOAD_P(void, object_ptr->voidptr_8));
  object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000f5f00_tmp, object->ptr_0);
  frame.slot_20 = object_ptr->s32_10;
  object_ptr->u32_10 = 0;
  frame.slot_1c = object_ptr->u32_14;
  object_ptr->u32_14 = 0;
  frame.slot_18 = object_ptr->u32_18;
  object_ptr->u32_18 = 0;
  FUN_003b7838(frame.slot_20, frame.slot_1c, frame.slot_2f);
  if (frame.slot_20 == 0)
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000f5f00_tmp, object->ptr_0);
  }
  else
  {
    FUN_00331254(frame.slot_20);
    object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000f5f00_tmp, object->ptr_0);
  }
  frame.slot_2c = object_ptr->s32_4;
  object_ptr->u32_4 = 0;
  frame.slot_28 = object_ptr->u32_8;
  object_ptr->u32_8 = 0;
  frame.slot_24 = object_ptr->u32_c;
  object_ptr->u32_c = 0;
  FUN_003b7a34(frame.slot_2c, frame.slot_28, &frame.slot_30);
  if (frame.slot_2c != 0)
  {
    FUN_00331254(frame.slot_2c);
  }
  return;
}
