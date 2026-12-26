/* GT PSP EBOOT 0x00424918 - leaf helper */
#include "p2_b16_01.h"
u8 *gen_p2_b16_01_00424918(Arg0Object_d936dc *object, s32 value2, Arg2Object_339e38 *object3, s32 *object4)
{
  Frame_00424918 frame;
  s32 *aux_ptr;
  s32 *temp_ptr;
  u32 result;
  LocalView_p2_b16_01_00424918_tmp2 *object_ptr;
  Vtable_00424918_object *item_ptr;
  u8 *call_ptr;
  if ((value2 == 0) && (((void *) object3) != (((void *) object) + 4)))
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b16_01_00424918_tmp2, object->ptr_0);
    FUN_00272aa0(&frame.slot_40);
    temp_ptr = &frame.slot_3c;
    do
    {
      aux_ptr = (s32 *) (((u8 *) temp_ptr) + 4);
      FUN_00272aa0(temp_ptr);
      temp_ptr = aux_ptr;
    }
    while (aux_ptr != (&frame.slot_34));
    if ((&frame.slot_3c) != object4)
    {
      FUN_f599_00257ad8(&frame.slot_3c, *object4);
    }
    if ((&frame.slot_38) == (&object3->s32_10))
    {
      temp_ptr = GT_LOAD_P(void, object_ptr->voidptr_2c);
    }
    else
    {
      FUN_56a5_00257ad8(&frame.slot_38, object3->s32_10);
      temp_ptr = GT_LOAD_P(void, object_ptr->voidptr_2c);
    }
    if (temp_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ad5a0);
      object_ptr = 0;
    }
    item_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) temp_ptr)[0]);
    GT_LOAD_FN(Vcall_00424918_1, item_ptr->ptr_cc)(temp_ptr, &frame.slot_40, 2, &frame.slot_3c);
    if (GT_LOAD_P(LocalView_p2_b16_01_00424918_tmp2, frame.slot_40) == 0)
    {
      FUN_00257b7c(gen_str_004ad5a0);
      object_ptr = 0;
    }
    item_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2_b16_01_00424918_tmp2, frame.slot_40))[0]);
    object_ptr = (void *) GT_LOAD_FN(Vcall_00424918_2, item_ptr->ptr_30)(GT_LOAD_P(LocalView_p2_b16_01_00424918_tmp2, frame.slot_40));
    for (temp_ptr = &frame.slot_38; FUN_4218_002579ec(temp_ptr), temp_ptr != (&frame.slot_3c); temp_ptr = (s32 *) (((u8 *) temp_ptr) + (-4)))
    {
    }

    FUN_002579ec(&frame.slot_40);
    result = 0;
    if (object_ptr == 0)
      goto label_1;
  }
  result = 1;
  label_1:
  call_ptr = FUN_00257c20(0x18, 4);

  if ((((void *) call_ptr) + 0x10) != 0)
  {
    thunk_FUN_422e_00272abc(((void *) call_ptr) + 0x10, object4);
    thunk_FUN_422e_00272abc(((void *) call_ptr) + 0x14, (s32 *) (((u8 *) object4) + 4));
  }
  FUN_0035b2b8(result, call_ptr, object3, ((void *) object) + 4);
  object->s32_14 = object->s32_14 + 1;
  return call_ptr;
}
