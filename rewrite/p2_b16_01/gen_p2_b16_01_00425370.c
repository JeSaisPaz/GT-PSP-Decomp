/* GT PSP EBOOT 0x00425370 - leaf helper */
#include "p2_b16_01.h"
LocalView_p2_b16_01_00425370_ptr4 *gen_p2_b16_01_00425370(Arg0Object_e3b637 *object, s32 *object2)
{
  Frame_00425370 frame;
  u8 word;
  s32 found;
  s32 *aux_ptr;
  s32 *temp_ptr;
  LocalView_p2_b16_01_00425370_ptr3 *object_ptr;
  LocalView_p2_b16_01_00425370_tmp *item_ptr;
  LocalView_p2_b16_01_00425370_ptr4 *node_ptr;
  Vtable_00425370_object *record_ptr;
  node_ptr = ((void *) object) + 4;
  GT_STORE_P(frame.slot_40 , node_ptr);
  if (((void *) GT_LOAD_P(LocalView_p2_b16_01_00425370_ptr3, object->ptr_8)) != 0)
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b16_01_00425370_ptr3, object->ptr_8);
    do
    {
      item_ptr = GT_LOAD_P(LocalView_p2_b16_01_00425370_tmp, object->ptr_0);
      FUN_00272aa0(&frame.slot_50);
      temp_ptr = &frame.slot_4c;
      do
      {
        aux_ptr = (s32 *) (((u8 *) temp_ptr) + 4);
        FUN_00272aa0(temp_ptr);
        temp_ptr = aux_ptr;
      }
      while (aux_ptr != (&frame.slot_44));
      if ((&frame.slot_4c) != (&object_ptr->s32_10))
      {
        FUN_56a5_00257ad8(&frame.slot_4c, object_ptr->s32_10);
      }
      if ((&frame.slot_48) == object2)
      {
        temp_ptr = (void *) GT_LOAD_P(LocalView_p2_b16_01_00425370_ptr3, item_ptr->ptr_2c);
      }
      else
      {
        FUN_f599_00257ad8(&frame.slot_48, *object2);
        temp_ptr = (void *) GT_LOAD_P(LocalView_p2_b16_01_00425370_ptr3, item_ptr->ptr_2c);
      }
      if (temp_ptr == 0)
      {
        FUN_00257b7c(gen_str_004ad5a0);
        item_ptr = 0;
      }
      record_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) temp_ptr)[0]);
      GT_LOAD_FN(Vcall_00425370_1, record_ptr->ptr_cc)(temp_ptr, &frame.slot_50, 2, &frame.slot_4c);
      temp_ptr = (void *) GT_LOAD_P(LocalView_p2_b16_01_00425370_tmp, frame.slot_50);
      if (GT_LOAD_P(LocalView_p2_b16_01_00425370_tmp, frame.slot_50) == 0)
      {
        FUN_00257b7c(gen_str_004ad5a0);
        item_ptr = 0;
      }
      record_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2_b16_01_00425370_tmp, frame.slot_50))[0]);
      found = GT_LOAD_FN(Vcall_00425370_2, record_ptr->ptr_30)(temp_ptr) != 0;
      for (temp_ptr = &frame.slot_48; FUN_4218_002579ec(temp_ptr), temp_ptr != (&frame.slot_4c); temp_ptr = (s32 *) (((u8 *) temp_ptr) + (-4)))
      {
      }

      FUN_002579ec(&frame.slot_50);
      if (!found)
      {
        temp_ptr = GT_LOAD_P(void, object_ptr->voidptr_8);
        node_ptr = (void *) object_ptr;
      }
      else
      {
        temp_ptr = GT_LOAD_P(void, object_ptr->voidptr_c);
      }
      object_ptr = (void *) temp_ptr;
    }
    while (temp_ptr != 0);
  }
  if (node_ptr != GT_LOAD_P(LocalView_p2_b16_01_00425370_ptr4, frame.slot_40))
  {
    item_ptr = GT_LOAD_P(LocalView_p2_b16_01_00425370_tmp, object->ptr_0);
    FUN_00272aa0(&frame.slot_50);
    object_ptr = (void *) (&frame.slot_4c);
    do
    {
      temp_ptr = ((void *) object_ptr) + 4;
      FUN_00272aa0(object_ptr);
      object_ptr = (void *) temp_ptr;
    }
    while (temp_ptr != (&frame.slot_44));
    if ((&frame.slot_4c) != object2)
    {
      FUN_f599_00257ad8(&frame.slot_4c, *object2);
    }
    if ((&frame.slot_48) == (&node_ptr->s32_10))
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b16_01_00425370_ptr3, item_ptr->ptr_2c);
    }
    else
    {
      FUN_56a5_00257ad8(&frame.slot_48, node_ptr->s32_10);
      object_ptr = GT_LOAD_P(LocalView_p2_b16_01_00425370_ptr3, item_ptr->ptr_2c);
    }
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ad5a0);
      item_ptr = 0;
    }
    record_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) object_ptr)[0]);
    GT_LOAD_FN(Vcall_00425370_1, record_ptr->ptr_cc)(object_ptr, &frame.slot_50, 2, &frame.slot_4c);
    if (GT_LOAD_P(LocalView_p2_b16_01_00425370_tmp, frame.slot_50) == 0)
    {
      FUN_00257b7c(gen_str_004ad5a0);
      item_ptr = 0;
    }
    record_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2_b16_01_00425370_tmp, frame.slot_50))[0]);
    found = GT_LOAD_FN(Vcall_00425370_2, record_ptr->ptr_30)(GT_LOAD_P(LocalView_p2_b16_01_00425370_tmp, frame.slot_50)) != 0;
    object_ptr = (void *) (&frame.slot_48);
    do
    {
      FUN_002579ec(object_ptr);
      word = ((void *) object_ptr) != (&frame.slot_4c);
      object_ptr = ((void *) object_ptr) + (-4);
    }
    while (word);
    FUN_002579ec(&frame.slot_50);
    if (!found)
    {
      return node_ptr;
    }
  }
  return GT_LOAD_P(LocalView_p2_b16_01_00425370_ptr4, frame.slot_40);
}
