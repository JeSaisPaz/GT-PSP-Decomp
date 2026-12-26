/* GT PSP EBOOT 0x000850ac - leaf helper */
#include "p3_alclean_01.h"
void p3al_p3_alclean_01_000850ac(Arg0Object_40e8e4 *object)
{
  Frame_000850ac frame;
  LocalView_p3_alclean_01_000850ac_ptr *object_ptr;
  s32 state;
  void *cursor;
  s32 offset;
  state = FUN_000844d4(object);
  if (state < 1)
  {
    return;
  }
  offset = 0;
  (void) cursor;
  do
  {
    GT_LOAD_FN(Vcall_000850ac_3, GT_LOAD_P(Vtable_000850ac_object, object->ptr_0)->ptr_28)(&frame.slot_30, object, offset);
    if (GT_LOAD_P(LocalView_p3_alclean_01_000850ac_obj1, frame.slot_30) != 0)
    {
      GT_LOAD_FN(Vcall_000850ac_1, GT_LOAD_P(Vtable_000850ac_obj1, GT_LOAD_P(LocalView_p3_alclean_01_000850ac_obj1, frame.slot_30)->ptr_0)->ptr_30)(GT_LOAD_P(LocalView_p3_alclean_01_000850ac_obj1, frame.slot_30));
    }
    object_ptr = GT_LOAD_P(LocalView_p3_alclean_01_000850ac_ptr, frame.slot_2c);
    if (GT_LOAD_P(LocalView_p3_alclean_01_000850ac_ptr, frame.slot_2c) == 0)
    {
      label_1:
      cursor = GT_LOAD_P(void, object->voidptr_0);

    }
    else
    {
      cursor = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p3_alclean_01_000850ac_ptr, frame.slot_2c))[1]);
      GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p3_alclean_01_000850ac_ptr, frame.slot_2c))[1], (void *) (cursor + (-1)));
      if (cursor == ((void *) 1))
      {
        GT_LOAD_FN(Vcall_000850ac_2, GT_LOAD_P(Vtable_000850ac_obj2, ((LocalView_p3_alclean_01_000850ac_obj2 *) GT_LOAD_P(LocalView_p3_alclean_01_000850ac_ptr, frame.slot_2c))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p3_alclean_01_000850ac_ptr, frame.slot_2c));
        cursor = GT_LOAD_P(void, object_ptr->voidptr_8);
        GT_STORE_P(object_ptr->ptr_8 , cursor + (-1));
        if (cursor == ((void *) 1))
        {
          GT_LOAD_FN(Vcall_000850ac_2, GT_LOAD_P(Vtable_000850ac_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
          goto label_1;
        }
        (void) cursor;
      }
      else
      {
        (void) cursor;
      }
    }
    GT_LOAD_FN(Vcall_000850ac_3, GT_LOAD_P(Vtable_000850ac_object, object->ptr_0)->ptr_30)(&frame.slot_30, object, offset);
    if (GT_LOAD_P(LocalView_p3_alclean_01_000850ac_obj1, frame.slot_30) != 0)
    {
      GT_LOAD_FN(Vcall_000850ac_1, GT_LOAD_P(Vtable_000850ac_obj1, GT_LOAD_P(LocalView_p3_alclean_01_000850ac_obj1, frame.slot_30)->ptr_0)->ptr_30)(GT_LOAD_P(LocalView_p3_alclean_01_000850ac_obj1, frame.slot_30));
    }
    object_ptr = GT_LOAD_P(LocalView_p3_alclean_01_000850ac_ptr, frame.slot_2c);
    if ((GT_LOAD_P(LocalView_p3_alclean_01_000850ac_ptr, frame.slot_2c) != 0) && ((cursor = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p3_alclean_01_000850ac_ptr, frame.slot_2c))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p3_alclean_01_000850ac_ptr, frame.slot_2c))[1], (void *) (cursor + (-1))), cursor == ((void *) 1))))
    {
      GT_LOAD_FN(Vcall_000850ac_2, GT_LOAD_P(Vtable_000850ac_obj2, ((LocalView_p3_alclean_01_000850ac_obj2 *) GT_LOAD_P(LocalView_p3_alclean_01_000850ac_ptr, frame.slot_2c))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p3_alclean_01_000850ac_ptr, frame.slot_2c));
      cursor = GT_LOAD_P(void, object_ptr->voidptr_8);
      GT_STORE_P(object_ptr->ptr_8 , cursor + (-1));
      if (cursor == ((void *) 1))
      {
        GT_LOAD_FN(Vcall_000850ac_2, GT_LOAD_P(Vtable_000850ac_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
      }
    }
    offset = offset + 1;
    if (state == offset)
    {
      return;
    }
    (void) cursor;
  }
  while (1);
}
