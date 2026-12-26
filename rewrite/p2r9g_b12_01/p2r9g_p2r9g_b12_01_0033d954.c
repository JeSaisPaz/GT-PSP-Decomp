/* GT PSP EBOOT 0x0033d954 - leaf helper */
#include "p2r9g_b12_01.h"
u32 p2r9g_p2r9g_b12_01_0033d954(Arg0Object_21adf6 *object, u32 *object2)
{
  LocalView_p2r9g_b12_01_0033d954_tmp *object_ptr;
  LocalView_p2r9g_b12_01_0033d954_ptr *item_ptr;
  s32 state;
  void *aux_ptr;
  s64 offset;
  aux_ptr = ((u8 *) object2) + 0x1a;
  item_ptr = ((void *) object) + 0x8dc;
  object_ptr = (void *) FUN_0033b144(item_ptr, aux_ptr);
  if (object_ptr == 0)
  {
    (void) object_ptr;
  }
  else
  {
    if ((object_ptr->s32_28 - 3U) < 2)
    {
      return 0;
    }
    (void) object_ptr;
  }
  object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_0033d954_2, GT_LOAD_P(Vtable_0033d954_object, object->ptr_0)->ptr_a0)(object));
  if (object_ptr == 0)
  {
    item_ptr = (void *) thunk_FUN_0033b360(item_ptr, aux_ptr);
    if (item_ptr != 0)
    {
      object_ptr = (void *) GT_LOAD_P(void, *((GT_PTR32(void) *) (void *) item_ptr));
      while (1)
      {
        state = FUN_0033b980(((void *) object_ptr) + 0x12, aux_ptr);
        if (state != 0)
        {
          object_ptr->u32_8 = *object2;
          FUN_0033b7cc(((void *) object_ptr) + 0x12, aux_ptr);
          if (object_ptr->s32_28 != 3)
          {
            object_ptr->u32_28 = 4;
          }
        }
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_01_0033d954_ptr, item_ptr->ptr_8);
        if (item_ptr == 0)
          break;
        object_ptr = (void *) GT_LOAD_P(void, *((GT_PTR32(void) *) (void *) item_ptr));
      }

    }
  }
  else
  {
    object_ptr = (void *) FUN_3c83_0033c2e4(object, aux_ptr, *object2, 0, 0xffffffff);
    if (((u32) ((__UINTPTR_TYPE__) object_ptr)) < 1)
    {
      return 0;
    }
    object_ptr = (void *) thunk_FUN_0033ae18(item_ptr, object_ptr);
    object_ptr->u32_28 = 4;
    offset = GT_LOAD_FN(Vcall_0033d954_1, GT_LOAD_P(Vtable_0033d954_obj1, ((LocalView_p2r9g_b12_01_0033d954_obj1 *) GT_LOAD_P(void, object->voidptr_b0))->ptr_0)->ptr_20)(((LocalView_p2r9g_b12_01_0033d954_obj1 *) GT_LOAD_P(void, object->voidptr_b0)));
    object_ptr->s64_48 = offset + object->s64_920;
  }
  FUN_0033c2ac(object);
  return 1;
}
