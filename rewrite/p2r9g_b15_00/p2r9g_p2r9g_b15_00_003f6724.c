/* GT PSP EBOOT 0x003f6724 - leaf helper */
#include "p2r9g_b15_00.h"
void p2r9g_p2r9g_b15_00_003f6724(Arg0Object_b917a1 *object, Arg1Object_b917a1 *object2, u32 value3, u8 *value4, s32 value5, s32 *object6)
{
  s32 *aux_ptr;
  s32 *temp_ptr;
  s32 state;
  s32 offset;
  LocalView_p2r9g_b15_00_003f6724_tmp4 *object_ptr;
  LocalView_p2r9g_b15_00_003f6724_tmp4 *item_ptr;
  while (1)
  {
    if (value4 == 0)
    {
      return;
    }
    if (value5 == 0)
    {
      return;
    }
    if ((value4 + value5) == ((void *) ((__INTPTR_TYPE__) 2)))
      break;
    if (((s32) (((u32) value5))) < ((s32) (((u32) ((__UINTPTR_TYPE__) value4)))))
    {
      object_ptr = (LocalView_p2r9g_b15_00_003f6724_tmp4 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) value4)) / 2));
      temp_ptr = ((void *) object) + ((((s32) ((__INTPTR_TYPE__) object_ptr)) * 2) * 4);
      aux_ptr = (void *) FUN_003f6370(object2, value3, temp_ptr);
      offset = (((u8 *) aux_ptr) - ((u8 *) object2)) >> 3;
      state = offset;
    }
    else
    {
      offset = value5 / 2;
      aux_ptr = ((void *) object2) + ((offset * 2) * 4);
      temp_ptr = (void *) FUN_003f6300(object, object2, aux_ptr, value4, value5, object6);
      object_ptr = (LocalView_p2r9g_b15_00_003f6724_tmp4 *) ((__INTPTR_TYPE__) ((((u8 *) temp_ptr) - ((u8 *) object)) >> 3));
      state = (((u8 *) aux_ptr) - ((u8 *) object2)) >> 3;
    }
    object6 = (s32 *) (((u8 *) temp_ptr) + ((state * 2) * 4));
    FUN_003f55f0(temp_ptr, object2, aux_ptr, object2);
    p2r9g_p2r9g_b15_00_003f6724(object, (void *) temp_ptr, (s32) ((__INTPTR_TYPE__) object6), (void *) object_ptr, offset, object6);
    value4 = (u8 *) ((__INTPTR_TYPE__) (value4 - ((u8 *) object_ptr)));
    value5 = value5 - offset;
    object = (void *) object6;
    object2 = (void *) aux_ptr;
  }

  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003f6724_tmp4, object2->ptr_0);
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003f6724_tmp4, object->ptr_0);
  offset = item_ptr->s32_134;
  state = object_ptr->s32_134;
  if (offset < state)
  {
    state = object->s32_4;
    object->s32_4 = object2->s32_4;
  }
  else
  {
    if (state < offset)
    {
      return;
    }
    state = object->s32_4;
    if (state <= object2->s32_4)
    {
      return;
    }
    object->s32_4 = object2->s32_4;
  }
  GT_STORE_P(object->ptr_0 , (void *) item_ptr);
  GT_STORE_P(object2->ptr_0 , (void *) object_ptr);
  object2->s32_4 = state;
  return;
}
