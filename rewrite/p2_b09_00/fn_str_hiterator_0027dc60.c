/* GT PSP EBOOT 0x0027dc60 - leaf helper */
#include "p2_b09_00.h"
void fn_str_hiterator_0027dc60(Arg0Object_3fe457 *object, Arg1Object_51a4b0 *object2)
{
  Frame_0027dc60 frame;
  LocalView_p2_b09_00_0027dc60_ptr *object_ptr;
  LocalView_p2_b09_00_0027dc60_tmp *item_ptr;
  s32 state;
  FnPtr_0027dc60_ptr2 word;
  Vtable_0027dc60_object2 *node_ptr;
  object_ptr = GT_LOAD_P(void, object2->voidptr_0);
  if ((object_ptr != 0) && ((item_ptr = (void *) GT_LOAD_FN(Vcall_0027dc60_4, GT_LOAD_P(Vtable_0027dc60_ptr, object_ptr->ptr_0)->ptr_90)(object_ptr), item_ptr != 0)))
  {
    object2 = GT_LOAD_P(void, object2->voidptr_0);
    if (object2 == 0)
    {
      FUN_00257b7c(gen_str_004ad5a0);
      item_ptr = 0;
    }
    else
    {
      item_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
    }
    GT_LOAD_FN(Vcall_0027dc60_2, GT_LOAD_P(Vtable_0027dc60_object2, *((GT_PTR32(void) *) (void *) (object2)))->ptr_a8)(&frame.slot_48, object2);
    while (1)
    {
      item_ptr = (void *) GT_LOAD_P(LocalView_p2_b09_00_0027dc60_ptr, frame.slot_48);
      if (GT_LOAD_P(LocalView_p2_b09_00_0027dc60_ptr, frame.slot_48) == 0)
      {
        FUN_00257b7c(gen_str_004ad604);
        object_ptr = 0;
      }
      else
      {
        object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2_b09_00_0027dc60_ptr, frame.slot_48)->voidptr_14);
      }
      state = GT_LOAD_FN(Vcall_0027dc60_5, GT_LOAD_P(Vtable_0027dc60_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
      if (state == 0)
        break;
      GT_LOAD_FN(Vcall_0027dc60_1, GT_LOAD_P(Vtable_0027dc60_obj1, ((LocalView_p2_b09_00_0027dc60_obj1 *) GT_LOAD_P(void, item_ptr->voidptr_14))->ptr_0)->ptr_c)(((LocalView_p2_b09_00_0027dc60_obj1 *) GT_LOAD_P(void, item_ptr->voidptr_14)));
      if (GT_LOAD_P(LocalView_p2_b09_00_0027dc60_ptr, frame.slot_48) == 0)
      {
        FUN_00257b7c(gen_str_004ad604);
        object_ptr = 0;
      }
      else
      {
        object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2_b09_00_0027dc60_ptr, frame.slot_48)->voidptr_14);
      }
      thunk_FUN_6c6e_00272abc(&frame.slot_44, ((void *) object_ptr) + 4);
      object_ptr = GT_LOAD_P(LocalView_p2_b09_00_0027dc60_ptr, frame.slot_44);
      if (GT_LOAD_P(LocalView_p2_b09_00_0027dc60_ptr, frame.slot_44) == 0)
      {
        FUN_00257b7c(gen_str_004ad5a0);
        item_ptr = 0;
      }
      else
      {
        node_ptr = (void *) GT_LOAD_P(Vtable_0027dc60_ptr, GT_LOAD_P(LocalView_p2_b09_00_0027dc60_ptr, frame.slot_44)->ptr_0);
      }
      GT_LOAD_FN(Vcall_0027dc60_3, node_ptr->ptr_84)(frame.slot_4c, object_ptr, 0);
      FUN_0027d8a0(frame.slot_40, object, frame.slot_4c);
      FUN_002579ec(frame.slot_4c);
      object_ptr = GT_LOAD_P(LocalView_p2_b09_00_0027dc60_ptr, frame.slot_44);
      if (frame.slot_40[0] != 0)
      {
        word = GT_LOAD_FN(FnPtr_0027dc60_ptr2, GT_LOAD_P(Vtable_0027dc60_object, object->ptr_0)->ptr_a0);
        if (GT_LOAD_P(LocalView_p2_b09_00_0027dc60_ptr, frame.slot_44) == 0)
        {
          FUN_00257b7c(gen_str_004ad5a0);
        }
        GT_LOAD_FN(Vcall_0027dc60_3, GT_LOAD_P(Vtable_0027dc60_ptr, object_ptr->ptr_0)->ptr_84)(frame.slot_50, object_ptr, 1);
        (*word)(object, frame.slot_40, frame.slot_50);
        FUN_002579ec(frame.slot_50);
      }
      FUN_4202_002579ec(frame.slot_40);
      FUN_002579ec(&frame.slot_44);
    }

    FUN_002579ec(&frame.slot_48);
  }
  return;
}
