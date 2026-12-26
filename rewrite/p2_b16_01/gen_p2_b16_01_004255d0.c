/* GT PSP EBOOT 0x004255d0 - leaf helper */
#include "p2_b16_01.h"
s32 *gen_p2_b16_01_004255d0(Arg0Object_a4f015 *object, s32 *object2)
{
  Frame_004255d0 frame;
  s32 *aux_ptr;
  s32 *temp_ptr;
  LocalView_p2_b16_01_004255d0_ptr3 *object_ptr;
  LocalView_p2_b16_01_004255d0_tmp *item_ptr;
  GT_STORE_P(frame.slot_40 , ((void *) object) + 4);
  if (((void *) GT_LOAD_P(LocalView_p2_b16_01_004255d0_ptr3, object->ptr_8)) != 0)
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b16_01_004255d0_ptr3, object->ptr_8);
    do
    {
      item_ptr = GT_LOAD_P(LocalView_p2_b16_01_004255d0_tmp, *(GT_PTR32(LocalView_p2_b16_01_004255d0_tmp) *) object);
      FUN_00272aa0(&frame.slot_50);
      temp_ptr = &frame.slot_4c;
      do
      {
        aux_ptr = (s32 *) (((u8 *) temp_ptr) + 4);
        FUN_00272aa0(temp_ptr);
        temp_ptr = aux_ptr;
      }
      while (aux_ptr != (&frame.slot_44));
      if ((&frame.slot_4c) != object2)
      {
        FUN_f599_00257ad8(&frame.slot_4c, *object2);
      }
      if ((&frame.slot_48) == (&object_ptr->s32_10))
      {
        temp_ptr = GT_LOAD_P(void, item_ptr->voidptr_2c);
      }
      else
      {
        FUN_56a5_00257ad8(&frame.slot_48, object_ptr->s32_10);
        temp_ptr = GT_LOAD_P(void, item_ptr->voidptr_2c);
      }
      if (temp_ptr == 0)
      {
        FUN_00257b7c(gen_str_004ad5a0);
        item_ptr = 0;
      }
      else
      {
        (void) item_ptr;
      }
      GT_LOAD_FN(Vcall_004255d0_1, GT_LOAD_P(Vtable_004255d0_object, *(GT_PTR32(Vtable_004255d0_object) *) temp_ptr)->ptr_cc)(temp_ptr, &frame.slot_50, 2, &frame.slot_4c);
      temp_ptr = (void *) GT_LOAD_P(LocalView_p2_b16_01_004255d0_obj1, frame.slot_50);
      if (GT_LOAD_P(LocalView_p2_b16_01_004255d0_obj1, frame.slot_50) == 0)
      {
        FUN_00257b7c(gen_str_004ad5a0);
        item_ptr = 0;
      }
      else
      {
      }
      item_ptr = (void *) GT_LOAD_FN(Vcall_004255d0_2, GT_LOAD_P(Vtable_004255d0_object, *(GT_PTR32(Vtable_004255d0_object) *) temp_ptr)->ptr_30)(temp_ptr);
      for (temp_ptr = &frame.slot_48; FUN_4218_002579ec(temp_ptr), (&frame.slot_4c) != temp_ptr; temp_ptr = (s32 *) (((u8 *) temp_ptr) + (-4)))
      {
      }

      FUN_002579ec(&frame.slot_50);
      if (item_ptr == 0)
      {
        temp_ptr = GT_LOAD_P(void, object_ptr->voidptr_c);
      }
      else
      {
        temp_ptr = GT_LOAD_P(void, object_ptr->voidptr_8);
        GT_STORE_P(frame.slot_40 , object_ptr);
      }
      object_ptr = (void *) temp_ptr;
    }
    while (temp_ptr != 0);
  }
  return (void *) GT_LOAD_P(LocalView_p2_b16_01_004255d0_ptr3, frame.slot_40);
}
