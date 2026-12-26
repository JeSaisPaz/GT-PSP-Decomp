/* GT PSP EBOOT 0x0027bd4c - leaf helper */
#include "p2r9g_b09_00.h"
void p2r9g_p2r9g_b09_00_0027bd4c(Arg0Object_7dd75d *object, Arg1Object_682b06 *object2, Arg2Object_31e67e *object3)
{
  Frame_0027bd4c frame;
  void *aux_ptr;
  s32 offset;
  s32 state;
  FnPtr_0027bd4c_ptr word;
  LocalView_p2r9g_b09_00_0027bd4c_obj1 *object_ptr;
  Vtable_0027bd4c_ptr2 *item_ptr;
  frame.slot_40 = FUN_002719bc(object3);
  FUN_002719e0(&frame.slot_58, object3, 0);
  offset = gen_data_004f2f04;
  FUN_4202_00265d68(&frame.slot_58);
  if (frame.slot_58 == offset)
  {
    FUN_002719e0(frame.slot_60, object3, 0);
    FUN_00299d14(&frame.slot_64);
    if (frame.slot_64 == 0)
    {
      FUN_00257b7c(gen_str_004ad348);
    }
    aux_ptr = (void *) FUN_00297c30(frame.slot_64);
    FUN_00277544(&frame.slot_5c, frame.slot_60, aux_ptr);
    if (((void *) object2) != (&frame.slot_5c))
    {
      FUN_00257ad8(object2, frame.slot_5c);
    }
    FUN_4202_002579ec(&frame.slot_5c);
    FUN_4202_002579ec(&frame.slot_64);
    FUN_00265d68(frame.slot_60);
    offset = object2->s32_0;
  }
  else
  {
    FUN_002719e0(&frame.slot_68, object3, 0);
    offset = gen_data_004f2f18;
    FUN_4202_00265d68(&frame.slot_68);
    if (frame.slot_68 == offset)
    {
      FUN_002719e0(frame.slot_70, object3, 0);
      GT_STORE_P(frame.slot_78 , (void *) object);
      thunk_FUN_32e0_00257ab8(frame.slot_74, &frame.slot_78);
      FUN_00277544(&frame.slot_6c, frame.slot_70, frame.slot_74);
      if (((void *) object2) != (&frame.slot_6c))
      {
        FUN_00257ad8(object2, frame.slot_6c);
      }
      FUN_4202_002579ec(&frame.slot_6c);
      FUN_002579ec(frame.slot_74);
      FUN_00265d68(frame.slot_70);
      offset = object2->s32_0;
    }
    else
      if (((u32) ((object3->s32_4 - object3->s32_0) >> 2)) < 2)
    {
      word = (FnPtr_0027bd4c_ptr) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_0027bd4c_ptr, GT_LOAD_P(Vtable_0027bd4c_object, object->ptr_0)->ptr_10c));
      FUN_002719e0(frame.slot_7c, object3, 0);
      (*word)(object, object2, frame.slot_7c);
      FUN_00265d68(frame.slot_7c);
      offset = object2->s32_0;
    }
    else
    {
      if (object != 0)
      {
        object_ptr = (void *) object;
        do
        {
          word = (FnPtr_0027bd4c_ptr) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_0027bd4c_ptr, GT_LOAD_P(Vtable_0027bd4c_ptr2, object_ptr->ptr_0)->ptr_10c));
          FUN_002719e0(frame.slot_80, object3, 0);
          (*word)(object_ptr, object2, frame.slot_80);
          FUN_00265d68(frame.slot_80);
          if (object2->s32_0 != 0)
            goto label_1;
          object_ptr = (void *) FUN_00278230(object_ptr);
        }
        while (object_ptr != 0);
      }
      offset = object2->s32_0;
    }
  }
  if (offset == 0)
  {
    FUN_002719e0(frame.slot_88, object3, 0);
    FUN_002719e0(frame.slot_90, object3, 0);
    aux_ptr = (void *) FUN_00257c20(0x38, 4);
    FUN_0027a914(aux_ptr, frame.slot_90);
    frame.slot_ac = (u32) ((__UINTPTR_TYPE__) aux_ptr);
    thunk_FUN_32e0_00257ab8(frame.slot_8c, &frame.slot_ac);
    FUN_00277544(&frame.slot_84, frame.slot_88, frame.slot_8c);
    if (((void *) object2) != (&frame.slot_84))
    {
      FUN_00257ad8(object2, frame.slot_84);
    }
    FUN_4202_002579ec(&frame.slot_84);
    FUN_002579ec(frame.slot_8c);
    FUN_00265d68(frame.slot_90);
    FUN_00265d68(frame.slot_88);
    FUN_002785c8(object, object2);
  }
  label_1:
  if (1 < frame.slot_40)
  {
    thunk_FUN_422e_00272ab4(&frame.slot_54, gen_arrs32_004f2ed8);
    FUN_00272aa0(frame.slot_50);
    offset = 1;
    object_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
    while (1)
    {
      if (object_ptr == 0)
      {
        FUN_00257b7c(gen_str_004ad358);
        state = 0;
      }
      item_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) object_ptr)[0]);
      word = (FnPtr_0027bd4c_ptr) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_0027bd4c_ptr, item_ptr->ptr_1c));
      FUN_00272aa0(frame.slot_94);
      (*word)(object_ptr, frame.slot_50, frame.slot_94);
      FUN_002579ec(frame.slot_94);
      state = FUN_0027828c(&frame.slot_54, frame.slot_50);
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b09_00_0027bd4c_obj1, frame.slot_54);
      if (state != 0)
      {
        if (GT_LOAD_P(LocalView_p2r9g_b09_00_0027bd4c_obj1, frame.slot_54) == 0)
        {
          FUN_00257b7c(gen_str_004ad360);
        }
        item_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(LocalView_p2r9g_b09_00_0027bd4c_obj1, frame.slot_54)))[0]);
        word = (FnPtr_0027bd4c_ptr) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_0027bd4c_ptr, item_ptr->ptr_10c));
        FUN_002719e0(frame.slot_98, object3, offset);
        (*word)(object_ptr, object2, frame.slot_98);
        FUN_00265d68(frame.slot_98);
        if (object2->s32_0 == 0)
        {
          FUN_002719e0(frame.slot_a0, object3, offset);
          FUN_002719e0(frame.slot_a8, object3, offset);
          aux_ptr = (void *) FUN_00257c20(0x38, 4);
          FUN_0027a914(aux_ptr, frame.slot_a8);
          frame.slot_b0 = (u32) ((__UINTPTR_TYPE__) aux_ptr);
          thunk_FUN_32e0_00257ab8(frame.slot_a4, &frame.slot_b0);
          FUN_00277544(&frame.slot_9c, frame.slot_a0, frame.slot_a4);
          if (((void *) object2) != (&frame.slot_9c))
          {
            FUN_00257ad8(object2, frame.slot_9c);
          }
          FUN_4202_002579ec(&frame.slot_9c);
          FUN_002579ec(frame.slot_a4);
          FUN_00265d68(frame.slot_a8);
          FUN_00265d68(frame.slot_a0);
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b09_00_0027bd4c_obj1, frame.slot_54);
          if (GT_LOAD_P(LocalView_p2r9g_b09_00_0027bd4c_obj1, frame.slot_54) == 0)
          {
            FUN_00257b7c(gen_str_004ad360);
          }
          FUN_002785c8(object_ptr, object2);
        }
      }
      offset = offset + 1;
      if (frame.slot_40 == offset)
        break;
      object_ptr = (void *) GT_LOAD_P(void, object2->voidptr_0);
    }

    FUN_002579ec(frame.slot_50);
    FUN_002579ec(&frame.slot_54);
  }

  return;
}
