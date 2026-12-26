/* GT PSP EBOOT 0x00273d80 - leaf helper */
#include "p2r9g_b09_00.h"
void fn_str_hiterator_00273d80(Arg0Object_1d6366 *object, Arg1Object_b1119f *object2, u32 value3)
{
  (void) value3;
  Frame_00273d80 frame;
  LocalView_p2r9g_b09_00_00273d80_tmp *object_ptr;
  s32 state;
  LocalView_p2r9g_b09_00_00273d80_ptr *item_ptr;
  void *cursor;
  FnPtr_00273d80_ptr2 word;
  void *aux_ptr;
  object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00273d80_2, GT_LOAD_P(Vtable_00273d80_object, object->ptr_0)->ptr_78)(object));
  if (object_ptr == 0)
  {
    object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00273d80_3, GT_LOAD_P(Vtable_00273d80_object, object->ptr_0)->ptr_90)(object));
    if (object_ptr != 0)
    {
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b09_00_00273d80_ptr, object2->ptr_0);
      if (item_ptr == 0)
      {
        FUN_00257b7c(gen_str_004ace38);
        object_ptr = 0;
      }
      else
      {
        object_ptr = (void *) GT_LOAD_P(Vtable_00273d80_ptr, item_ptr->ptr_0);
      }
      GT_LOAD_FN(Vcall_00273d80_4, GT_LOAD_P(Vtable_00273d80_ptr, item_ptr->ptr_0)->ptr_a8)(&frame.slot_44, item_ptr);
      while (1)
      {
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b09_00_00273d80_ptr, frame.slot_44);
        if (GT_LOAD_P(LocalView_p2r9g_b09_00_00273d80_ptr, frame.slot_44) == 0)
        {
          FUN_00257b7c(gen_str_004ace90);
          item_ptr = 0;
        }
        else
        {
          item_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b09_00_00273d80_ptr, frame.slot_44)->voidptr_14);
        }
        state = GT_LOAD_FN(Vcall_00273d80_5, GT_LOAD_P(Vtable_00273d80_ptr, item_ptr->ptr_0)->ptr_8)(item_ptr);
        if (state == 0)
          break;
        GT_LOAD_FN(Vcall_00273d80_1, GT_LOAD_P(Vtable_00273d80_obj1, ((LocalView_p2r9g_b09_00_00273d80_obj1 *) GT_LOAD_P(void, object_ptr->voidptr_14))->ptr_0)->ptr_c)(((LocalView_p2r9g_b09_00_00273d80_obj1 *) GT_LOAD_P(void, object_ptr->voidptr_14)));
        if (GT_LOAD_P(LocalView_p2r9g_b09_00_00273d80_ptr, frame.slot_44) == 0)
        {
          FUN_00257b7c(gen_str_004ace90);
          item_ptr = 0;
        }
        else
        {
          item_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b09_00_00273d80_ptr, frame.slot_44)->voidptr_14);
        }
        thunk_FUN_1a9a_00257a78(frame.slot_40, ((void *) item_ptr) + 4);
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b09_00_00273d80_tmp, frame.slot_40[0]);
        word = (FnPtr_00273d80_ptr2) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_00273d80_ptr2, GT_LOAD_P(Vtable_00273d80_object, object->ptr_0)->ptr_a0));
        if (GT_LOAD_P(LocalView_p2r9g_b09_00_00273d80_tmp, frame.slot_40[0]) == 0)
        {
          FUN_00257b7c(gen_str_004ace38);
        }
        GT_LOAD_FN(Vcall_00273d80_6, GT_LOAD_P(Vtable_00273d80_ptr, item_ptr->ptr_0)->ptr_84)(frame.slot_4c, item_ptr, 0);
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b09_00_00273d80_tmp, frame.slot_40[0]);
        if (GT_LOAD_P(LocalView_p2r9g_b09_00_00273d80_tmp, frame.slot_40[0]) == 0)
        {
          FUN_00257b7c(gen_str_004ace38);
          object_ptr = 0;
        }
        else
        {
          object_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b09_00_00273d80_tmp, frame.slot_40[0])->voidptr_0);
        }
        GT_LOAD_FN(Vcall_00273d80_6, GT_LOAD_P(Vtable_00273d80_ptr, item_ptr->ptr_0)->ptr_84)(frame.slot_50, item_ptr, 1);
        (*word)(object, frame.slot_4c, frame.slot_50);
        FUN_002579ec(frame.slot_50);
        FUN_002579ec(frame.slot_4c);
        FUN_002579ec(frame.slot_40);
      }

      FUN_002579ec(&frame.slot_44);
    }
  }
  else
  {
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b09_00_00273d80_ptr, object2->ptr_0);
    if (item_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ace38);
      object_ptr = 0;
    }
    else
    {
      object_ptr = (void *) GT_LOAD_P(Vtable_00273d80_ptr, item_ptr->ptr_0);
    }
    object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00273d80_3, GT_LOAD_P(Vtable_00273d80_ptr, item_ptr->ptr_0)->ptr_7c)(item_ptr));
    GT_LOAD_FN(Vcall_00273d80_4, GT_LOAD_P(Vtable_00273d80_object, object->ptr_0)->ptr_80)(object, object_ptr);
    if (object_ptr != 0)
    {
      cursor = 0;
      state = GT_LOAD_P(Vtable_00273d80_object, object->ptr_0);
      while (1)
      {
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b09_00_00273d80_ptr, object2->ptr_0);
        word = (FnPtr_00273d80_ptr2) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_00273d80_ptr2, GT_LOAD_P(Vtable_00273d80_object, object->ptr_0)->ptr_88));
        if (item_ptr == 0)
        {
          FUN_00257b7c(gen_str_004ace38);
        }
        GT_LOAD_FN(Vcall_00273d80_6, GT_LOAD_P(Vtable_00273d80_ptr, item_ptr->ptr_0)->ptr_84)(frame.slot_48, item_ptr, cursor);
        (*word)(object, cursor, frame.slot_48);
        aux_ptr = cursor + 1;
        FUN_002579ec(frame.slot_48);
        if (object_ptr == aux_ptr)
          break;
        state = GT_LOAD_P(Vtable_00273d80_object, object->ptr_0);
      }

    }
  }
  return;
}
