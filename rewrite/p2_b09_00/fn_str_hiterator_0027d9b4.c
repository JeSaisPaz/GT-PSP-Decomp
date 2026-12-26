/* GT PSP EBOOT 0x0027d9b4 - leaf helper */
#include "p2_b09_00.h"
u32 fn_str_hiterator_0027d9b4(Arg0Object_6efe43 *object, Arg1Object_386b81 *object2)
{
  Frame_0027d9b4 frame;
  s32 state;
  LocalView_p2_b09_00_0027d9b4_tmp2 *object_ptr;
  LocalView_p2_b09_00_0027d9b4_ptr *item_ptr;
  FnPtr_0027d9b4_ptr2 word;
  Vtable_0027d9b4_tmp2 *node_ptr;
  item_ptr = GT_LOAD_P(LocalView_p2_b09_00_0027d9b4_ptr, object2->ptr_0);
  if (item_ptr == 0)
  {
    FUN_00257b7c(gen_str_004ad5a0);
  }
  GT_LOAD_FN(Vcall_0027d9b4_3, GT_LOAD_P(Vtable_0027d9b4_ptr, item_ptr->ptr_0)->ptr_a8)(&frame.slot_48, item_ptr);
  while (1)
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_p2_b09_00_0027d9b4_ptr, frame.slot_48);
    if (GT_LOAD_P(LocalView_p2_b09_00_0027d9b4_ptr, frame.slot_48) == 0)
    {
      FUN_00257b7c(gen_str_004ad604);
      item_ptr = 0;
    }
    else
    {
      item_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2_b09_00_0027d9b4_ptr, frame.slot_48)->voidptr_14);
    }
    state = GT_LOAD_FN(Vcall_0027d9b4_4, GT_LOAD_P(Vtable_0027d9b4_ptr, item_ptr->ptr_0)->ptr_8)(item_ptr);
    if (state == 0)
      break;
    GT_LOAD_FN(Vcall_0027d9b4_1, GT_LOAD_P(Vtable_0027d9b4_obj1, ((LocalView_p2_b09_00_0027d9b4_obj1 *) GT_LOAD_P(void, object_ptr->voidptr_14))->ptr_0)->ptr_c)(((LocalView_p2_b09_00_0027d9b4_obj1 *) GT_LOAD_P(void, object_ptr->voidptr_14)));
    if (GT_LOAD_P(LocalView_p2_b09_00_0027d9b4_ptr, frame.slot_48) == 0)
    {
      FUN_00257b7c(gen_str_004ad604);
      item_ptr = 0;
    }
    else
    {
      item_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2_b09_00_0027d9b4_ptr, frame.slot_48)->voidptr_14);
    }
    thunk_FUN_6c6e_00272abc(&frame.slot_44, ((void *) item_ptr) + 4);
    item_ptr = GT_LOAD_P(LocalView_p2_b09_00_0027d9b4_ptr, frame.slot_44);
    if (GT_LOAD_P(LocalView_p2_b09_00_0027d9b4_ptr, frame.slot_44) == 0)
    {
      FUN_00257b7c(gen_str_004ad5a0);
      object_ptr = 0;
    }
    else
    {
      node_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2_b09_00_0027d9b4_ptr, frame.slot_44)->voidptr_0);
    }
    GT_LOAD_FN(Vcall_0027d9b4_2, node_ptr->ptr_84)(frame.slot_4c, item_ptr, 0);
    FUN_0027d8a0(frame.slot_40, object, frame.slot_4c);
    FUN_002579ec(frame.slot_4c);
    item_ptr = GT_LOAD_P(LocalView_p2_b09_00_0027d9b4_ptr, frame.slot_44);
    if (frame.slot_40[0] != 0)
    {
      word = GT_LOAD_FN(FnPtr_0027d9b4_ptr2, GT_LOAD_P(Vtable_0027d9b4_object, object->ptr_0)->ptr_a0);
      if (GT_LOAD_P(LocalView_p2_b09_00_0027d9b4_ptr, frame.slot_44) == 0)
      {
        FUN_00257b7c(gen_str_004ad5a0);
      }
      GT_LOAD_FN(Vcall_0027d9b4_2, GT_LOAD_P(Vtable_0027d9b4_ptr, item_ptr->ptr_0)->ptr_84)(frame.slot_50, item_ptr, 1);
      (*word)(object, frame.slot_40, frame.slot_50);
      FUN_002579ec(frame.slot_50);
    }
    FUN_4202_002579ec(frame.slot_40);
    FUN_002579ec(&frame.slot_44);
  }

  return FUN_002579ec(&frame.slot_48);
}
