/* GT PSP EBOOT 0x00084988 - leaf helper */
#include "p2r9s_b02_00.h"
void p2r9s_p2r9s_b02_00_00084988(Arg0Object_2cc2cc *object, u32 value2, Arg2Object_48cc07 *object3, Arg3Object_4ed78c *object4, u32 value5, float fvalue6, float fvalue7, float fvalue8)
{
  (void) value5;
  (void) fvalue6;
  (void) fvalue7;
  (void) fvalue8;
  Frame_00084988 frame;
  s32 state;
  void *cursor;
  LocalView_p2r9s_b02_00_00084988_ptr *object_ptr;
  s32 status;
  FnPtr_00084988_ptr2 word;
  s32 offset;
  if (((object3 != 0) && (object4 != 0)) && ((state = GT_LOAD_FN(Vcall_00084988_3, GT_LOAD_P(Vtable_00084988_object, object->ptr_0)->ptr_24)(object), 0 < state)))
  {
    offset = 0;
    (void) cursor;
    while (1)
    {
      GT_LOAD_FN(Vcall_00084988_4, GT_LOAD_P(Vtable_00084988_object, object->ptr_0)->ptr_28)(&frame.slot_38, object, offset);
      if (GT_LOAD_P(LocalView_p2r9s_b02_00_00084988_obj1, frame.slot_38) != 0)
      {
        object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00084988_5, GT_LOAD_P(Vtable_00084988_object3, object3->ptr_0)->ptr_18)(object3, offset));
        cursor = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00084988_6, GT_LOAD_P(Vtable_00084988_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr));
        if (((cursor != 0) && ((cursor = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00084988_6, GT_LOAD_P(Vtable_00084988_ptr, object_ptr->ptr_0)->ptr_10)(object_ptr)), cursor != 0))) && ((cursor = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00084988_5, GT_LOAD_P(Vtable_00084988_object3, object3->ptr_0)->ptr_1c)(object3, offset)), cursor != 0)))
        {
          status = GT_LOAD_FN(Vcall_00084988_7, GT_LOAD_P(Vtable_00084988_object4, object4->ptr_0)->ptr_64)(object4);
          GT_LOAD_FN(Vcall_00084988_1, GT_LOAD_P(Vtable_00084988_obj1, GT_LOAD_P(LocalView_p2r9s_b02_00_00084988_obj1, frame.slot_38)->ptr_0)->ptr_10)(GT_LOAD_P(LocalView_p2r9s_b02_00_00084988_obj1, frame.slot_38), value2, cursor, object4, offset == status);
          object_ptr = (void *) GT_LOAD_P(void, gen_ptr_004fbaac);
          word = (FnPtr_00084988_ptr2) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_00084988_ptr2, GT_LOAD_P(Vtable_00084988_gen_ptr_004fbaac, ((LocalView_p2r9s_b02_00_00084988_gen_ptr_004fbaac *) GT_LOAD_P(void, gen_ptr_004fbaac))->ptr_0)->ptr_1c));
          GT_STORE_P(frame.slot_40 , (void *) GT_LOAD_P(LocalView_p2r9s_b02_00_00084988_obj1, frame.slot_38));
          GT_STORE_P(frame.slot_3c , (void *) GT_LOAD_P(LocalView_p2r9s_b02_00_00084988_ptr, frame.slot_34));
          if (GT_LOAD_P(LocalView_p2r9s_b02_00_00084988_ptr, frame.slot_34) != 0)
          {
            ((u32 *) GT_LOAD_P(LocalView_p2r9s_b02_00_00084988_ptr, frame.slot_34))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9s_b02_00_00084988_ptr, frame.slot_34))[1] + 1;
          }
          (*word)(object_ptr, &frame.slot_40);
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b02_00_00084988_ptr, frame.slot_3c);
          if ((GT_LOAD_P(LocalView_p2r9s_b02_00_00084988_ptr, frame.slot_3c) != 0) && ((cursor = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b02_00_00084988_ptr, frame.slot_3c))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b02_00_00084988_ptr, frame.slot_3c))[1], (void *) (cursor + (-1))), cursor == ((void *) ((__INTPTR_TYPE__) 1)))))
          {
            GT_LOAD_FN(Vcall_00084988_2, GT_LOAD_P(Vtable_00084988_obj2, ((LocalView_p2r9s_b02_00_00084988_obj2 *) GT_LOAD_P(LocalView_p2r9s_b02_00_00084988_ptr, frame.slot_3c))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9s_b02_00_00084988_ptr, frame.slot_3c));
            cursor = (void *) GT_LOAD_P(void, object_ptr->voidptr_8);
            GT_STORE_P(object_ptr->ptr_8 , (void *) (cursor + (-1)));
            if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
            {
              GT_LOAD_FN(Vcall_00084988_6, GT_LOAD_P(Vtable_00084988_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
            }
          }
        }
      }
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b02_00_00084988_ptr, frame.slot_34);
      if ((GT_LOAD_P(LocalView_p2r9s_b02_00_00084988_ptr, frame.slot_34) != 0) && ((cursor = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b02_00_00084988_ptr, frame.slot_34))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b02_00_00084988_ptr, frame.slot_34))[1], (void *) (cursor + (-1))), cursor == ((void *) ((__INTPTR_TYPE__) 1)))))
      {
        GT_LOAD_FN(Vcall_00084988_2, GT_LOAD_P(Vtable_00084988_obj3, ((LocalView_p2r9s_b02_00_00084988_obj3 *) GT_LOAD_P(LocalView_p2r9s_b02_00_00084988_ptr, frame.slot_34))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9s_b02_00_00084988_ptr, frame.slot_34));
        cursor = (void *) GT_LOAD_P(void, object_ptr->voidptr_8);
        GT_STORE_P(object_ptr->ptr_8 , (void *) (cursor + (-1)));
        if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_00084988_6, GT_LOAD_P(Vtable_00084988_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
        }
      }
      offset = offset + 1;
      if (state == offset)
        break;
      (void) cursor;
    }

  }
  return;
}
