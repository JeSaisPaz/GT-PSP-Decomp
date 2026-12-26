/* GT PSP EBOOT 0x00358a20 - leaf helper */
#include "p2r9g_b13_00.h"
void p2r9g_p2r9g_b13_00_00358a20(Arg0Object_38f98f *value)
{
  s32 offset;
  LocalView_p2r9g_b13_00_00358a20_ptr *object_ptr;
  u32 state;
  s32 *aux_ptr;
  void *cursor;
  u32 delta;
  cursor = (void *) GT_LOAD_P(void, value->voidptr_4);
  if (cursor == 0)
  {
    cursor = (void *) GT_LOAD_P(void, value->voidptr_c);
  }
  else
  {
    state = value->u32_8;
    delta = 0;
    if (state != 0)
    {
      offset = 0;
      do
      {
        object_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (offset + cursor))));
        if (object_ptr != 0)
        {
          cursor = (void *) FUN_0035c804(((void *) object_ptr) + 4, 0xffffffff);
          if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_00358a20_1, GT_LOAD_P(Vtable_00358a20_ptr, object_ptr->ptr_0)->ptr_4)(object_ptr);
            cursor = (void *) GT_LOAD_P(void, value->voidptr_4);
          }
          else
          {
            cursor = (void *) GT_LOAD_P(void, value->voidptr_4);
          }
          state = value->u32_8;
        }
        delta = delta + 1;
        offset = delta * 4;
      }
      while (delta < state);
      if (cursor == 0)
      {
        cursor = (void *) GT_LOAD_P(void, value->voidptr_c);
        goto label_1;
      }
    }
    thunk_FUN_00360654(value->s32_4);
    cursor = (void *) GT_LOAD_P(void, value->voidptr_c);
  }
  label_1:
  if (cursor == 0)
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_00358a20_ptr, value->ptr_10);
  }
  else
  {
    state = value->u32_8;
    delta = 0;
    if (state != 0)
    {
      do
      {
        object_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) ((delta * 4) + cursor))));
        if (object_ptr != 0)
        {
          cursor = (void *) FUN_0035c804(((void *) object_ptr) + 4, 0xffffffff);
          if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
          {
            GT_LOAD_FN(Vcall_00358a20_1, GT_LOAD_P(Vtable_00358a20_ptr, object_ptr->ptr_0)->ptr_4)(object_ptr);
            state = value->u32_8;
          }
          else
          {
            state = value->u32_8;
          }
          cursor = (void *) GT_LOAD_P(void, value->voidptr_c);
        }
        delta = delta + 1;
      }
      while (delta < state);
      if (cursor == 0)
      {
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_00358a20_ptr, value->ptr_10);
        goto label_2;
      }
    }
    thunk_FUN_00360654(value->s32_c);
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_00358a20_ptr, value->ptr_10);
  }

  label_2:
  if (object_ptr != 0)
  {
    cursor = 0;
    aux_ptr = (void *) object_ptr;
    do
    {
      cursor = cursor + 4;
      if (object_ptr->s32_0 != 0)
      {
        thunk_FUN_00360654(object_ptr->s32_0);
        aux_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b13_00_00358a20_ptr, value->ptr_10);
      }
      object_ptr = ((s32) ((__INTPTR_TYPE__) aux_ptr)) + cursor;
    }
    while (cursor != ((void *) ((__INTPTR_TYPE__) 0x18)));
    if (aux_ptr != 0)
    {
      thunk_FUN_1eba_0035dfc0(aux_ptr);
      return;
    }
  }

  return;
}
