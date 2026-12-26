/* GT PSP EBOOT 0x004247ac - leaf helper */
#include "p2_b16_01.h"
s32 *gen_p2_b16_01_004247ac(Arg0Object_7fa3cd *object, s32 *object2)
{
  Frame_004247ac frame;
  s32 *aux_ptr;
  s32 *temp_ptr;
  LocalView_p2_b16_01_004247ac_ptr3 *object_ptr;
  LocalView_p2_b16_01_004247ac_tmp *item_ptr;
  s32 found;
  Vtable_004247ac_object *node_ptr;
  GT_STORE_P(frame.slot_40 , ((void *) object) + 4);
  if (((void *) GT_LOAD_P(LocalView_p2_b16_01_004247ac_ptr3, object->ptr_8)) != 0)
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b16_01_004247ac_ptr3, object->ptr_8);
    do
    {
      item_ptr = GT_LOAD_P(LocalView_p2_b16_01_004247ac_tmp, object->ptr_0);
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
        temp_ptr = GT_LOAD_P(void, item_ptr->voidptr_2c);
      }
      else
      {
        FUN_f599_00257ad8(&frame.slot_48, *object2);
        temp_ptr = GT_LOAD_P(void, item_ptr->voidptr_2c);
      }
      if (temp_ptr == 0)
      {
        FUN_00257b7c(gen_str_004ad5a0);
        item_ptr = 0;
      }
      node_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) temp_ptr)[0]);
      GT_LOAD_FN(Vcall_004247ac_1, node_ptr->ptr_cc)(temp_ptr, &frame.slot_50, 2, &frame.slot_4c);
      temp_ptr = (void *) GT_LOAD_P(LocalView_p2_b16_01_004247ac_obj1, frame.slot_50);
      if (GT_LOAD_P(LocalView_p2_b16_01_004247ac_obj1, frame.slot_50) == 0)
      {
        FUN_00257b7c(gen_str_004ad5a0);
        item_ptr = 0;
      }
      node_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2_b16_01_004247ac_obj1, frame.slot_50))[0]);
      found = GT_LOAD_FN(Vcall_004247ac_2, node_ptr->ptr_30)(temp_ptr) != 0;
      for (temp_ptr = &frame.slot_48; FUN_4218_002579ec(temp_ptr), (&frame.slot_4c) != temp_ptr; temp_ptr = (s32 *) (((u8 *) temp_ptr) + (-4)))
      {
      }

      FUN_002579ec(&frame.slot_50);
      if (!found)
      {
        temp_ptr = GT_LOAD_P(void, object_ptr->voidptr_8);
        GT_STORE_P(frame.slot_40 , object_ptr);
      }
      else
      {
        temp_ptr = GT_LOAD_P(void, object_ptr->voidptr_c);
      }
      object_ptr = (void *) temp_ptr;
    }
    while (temp_ptr != 0);
  }
  return (void *) GT_LOAD_P(LocalView_p2_b16_01_004247ac_ptr3, frame.slot_40);
}
