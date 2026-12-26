/* GT PSP EBOOT 0x00288e2c - leaf helper */
#include "p2r9g_b10_00.h"
Arg0Object_a9a755 *fn_str_mdeclvalue_00288e2c(Arg0Object_a9a755 *object, Arg1Object_452609 *value2, Arg2Object_31e67e *object3)
{
  Frame_00288e2c frame;
  s32 result;
  void *cursor;
  LocalView_p2r9g_b10_00_00288e2c_tmp3 *object_ptr;
  u32 state;
  s32 *aux_ptr;
  u32 offset;
  FUN_00257ab8(object, gen_arrs32_004f2ed8);
  FUN_002719e0(&frame.slot_3c, object3, 0);
  cursor = GT_LOAD_P(void, gen_ptr_004f2f04);
  FUN_00265d68(&frame.slot_3c);
  if (((u32) frame.slot_3c) == ((u32) ((__UINTPTR_TYPE__) cursor)))
  {
    if (((void *) object) == ((void *) (&value2->u32_24)))
    {
      cursor = (void *) GT_LOAD_P(Vtable_00288e2c_object, object->ptr_0);
    }
    else
    {
      FUN_00257ad8(object, value2->u32_24);
      cursor = (void *) GT_LOAD_P(Vtable_00288e2c_object, object->ptr_0);
    }
  }
  else
  {
    FUN_002719e0(&frame.slot_40, object3, 0);
    cursor = GT_LOAD_P(void, gen_ptr_004f2f18);
    FUN_00265d68(&frame.slot_40);
    if (((u32) frame.slot_40) == ((u32) ((__UINTPTR_TYPE__) cursor)))
    {
      if (((void *) object) == ((void *) (&value2->u32_20)))
      {
        cursor = (void *) GT_LOAD_P(Vtable_00288e2c_object, object->ptr_0);
      }
      else
      {
        FUN_00257ad8(object, value2->u32_20);
        cursor = (void *) GT_LOAD_P(Vtable_00288e2c_object, object->ptr_0);
      }
    }
    else
    {
      thunk_FUN_00257a78(frame.slot_38, &value2->u32_20);
      if (frame.slot_38[0] != 0)
      {
        do
        {
          cursor = (void *) ((__INTPTR_TYPE__) frame.slot_38[0]);
          FUN_002719e0(frame.slot_44, object3, 0);
          object_ptr = (void *) FUN_00427010(cursor + 0x24, frame.slot_44);
          FUN_1eba_00265d68(frame.slot_44);
          cursor = (void *) ((__INTPTR_TYPE__) frame.slot_38[0]);
          if (frame.slot_38[0] == 0)
          {
            FUN_00257b7c(gen_str_004add54);
          }
          result = frame.slot_38[0];
          if ((cursor + 0x28) != object_ptr)
          {
            if (((void *) object) != ((void *) (&object_ptr->u32_14)))
            {
              FUN_00257ad8(object, object_ptr->u32_14);
            }
            break;
          }
          if (((u32) ((object3->s32_4 - object3->s32_0) >> 2)) < 2)
            break;
          if (frame.slot_38[0] == 0)
          {
            FUN_70d5_00257b7c(gen_str_004add54, 0);
          }
          FUN_002aa358(&frame.slot_48, result);
          FUN_56a5_00257ad8(frame.slot_38, frame.slot_48);
          FUN_002579ec(&frame.slot_48);
        }
        while (frame.slot_38[0] != 0);
      }
      FUN_4202_002579ec(frame.slot_38);
      cursor = (void *) GT_LOAD_P(Vtable_00288e2c_object, object->ptr_0);
    }
  }
  offset = 1;
  if (cursor != 0)
  {
    for (; state = FUN_002719bc(object3), offset < state; offset = offset + 1)
    {
      if (GT_LOAD_P(Vtable_00288e2c_object, object->ptr_0) == 0)
      {
        FUN_00257b7c(gen_str_004add60);
        cursor = 0;
      }
      else
      {
        cursor = (void *) GT_LOAD_P(void, GT_LOAD_P(Vtable_00288e2c_object, object->ptr_0)->voidptr_14);
      }
      if (cursor == ((void *) ((__INTPTR_TYPE__) 8)))
      {
        return object;
      }
      aux_ptr = (void *) GT_LOAD_P(Vtable_00288e2c_object, object->ptr_0);
      if (aux_ptr == 0)
      {
        FUN_00257b7c(gen_str_004add60);
        cursor = 0;
      }
      else
      {
        cursor = (void *) ((__INTPTR_TYPE__) (*aux_ptr));
      }
      GT_LOAD_FN(Vcall_00288e2c_1, GT_LOAD_P(Vtable_00288e2c_object, *(GT_PTR32(Vtable_00288e2c_object) *) aux_ptr)->ptr_18)(frame.slot_38, aux_ptr);
      cursor = (void *) ((__INTPTR_TYPE__) frame.slot_38[0]);
      if (frame.slot_38[0] != 0)
      {
        FUN_002719e0(frame.slot_4c, object3, offset);
        object_ptr = (void *) FUN_00427010(cursor + 0x24, frame.slot_4c);
        FUN_1eba_00265d68(frame.slot_4c);
        cursor = (void *) ((__INTPTR_TYPE__) frame.slot_38[0]);
        if (frame.slot_38[0] == 0)
        {
          FUN_00257b7c(gen_str_004add54);
        }
        if (object_ptr == (cursor + 0x28))
        {
          FUN_e187_00257ab8(&frame.slot_50, gen_arrs32_004f2ed8);
          if (((void *) object) != (&frame.slot_50))
          {
            FUN_00257ad8(object, frame.slot_50);
          }
          FUN_4202_002579ec(&frame.slot_50);
          FUN_4202_002579ec(frame.slot_38);
          return object;
        }
        if (((void *) object) != ((void *) (&object_ptr->u32_14)))
        {
          FUN_00257ad8(object, object_ptr->u32_14);
        }
      }
      FUN_4202_002579ec(frame.slot_38);
    }

  }
  return object;
}
