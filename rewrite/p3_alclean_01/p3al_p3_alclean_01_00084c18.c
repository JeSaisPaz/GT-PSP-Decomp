/* GT PSP EBOOT 0x00084c18 - leaf helper */
#include "p3_alclean_01.h"
void p3al_p3_alclean_01_00084c18(Arg0Object_48b29b *object, u32 value2, Arg2Object_919ce0 *object3, u32 value4, u32 value5, u32 value6, float fvalue7)
{
  Frame_00084c18 frame;
  LocalView_p3_alclean_01_00084c18_ptr *object_ptr;
  s32 state;
  s32 offset;
  s32 delta;
  LocalView_p3_alclean_01_00084c18_obj2 *cursor;
  if ((object3 != 0) && ((state = GT_LOAD_FN(Vcall_00084c18_3, GT_LOAD_P(Vtable_00084c18_object, object->ptr_0)->ptr_2c)(object, gt_ptr_from_u32(value2), object3, value4, gt_ptr_from_u32(value5), value6, fvalue7), 0 < state)))
  {
    delta = 0;
    offset = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_00084c18_object, object->ptr_0);
    while (1)
    {
      GT_LOAD_FN(Vcall_00084c18_4, GT_LOAD_P(Vtable_00084c18_object, object->ptr_0)->ptr_30)(&frame.slot_30, object, delta);
      if ((GT_LOAD_P(LocalView_p3_alclean_01_00084c18_obj1, frame.slot_30) != 0) && ((offset = GT_LOAD_FN(Vcall_00084c18_5, GT_LOAD_P(Vtable_00084c18_object3, object3->ptr_0)->ptr_1c)(object3, delta), offset != 0)))
      {
        GT_LOAD_FN(Vcall_00084c18_1, GT_LOAD_P(Vtable_00084c18_obj1, GT_LOAD_P(LocalView_p3_alclean_01_00084c18_obj1, frame.slot_30)->ptr_0)->ptr_14)(GT_LOAD_P(LocalView_p3_alclean_01_00084c18_obj1, frame.slot_30), value2, offset);
      }
      object_ptr = (void *) GT_LOAD_P(LocalView_p3_alclean_01_00084c18_obj2, frame.slot_2c);
      if ((GT_LOAD_P(LocalView_p3_alclean_01_00084c18_obj2, frame.slot_2c) != 0) && ((cursor = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p3_alclean_01_00084c18_obj2, frame.slot_2c))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p3_alclean_01_00084c18_obj2, frame.slot_2c))[1], (void *) ((void *) (((void *) cursor) + (-1)))), cursor == ((void *) 1))))
      {
        GT_LOAD_FN(Vcall_00084c18_2, GT_LOAD_P(Vtable_00084c18_obj2, GT_LOAD_P(LocalView_p3_alclean_01_00084c18_obj2, frame.slot_2c)->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p3_alclean_01_00084c18_obj2, frame.slot_2c));
        offset = object_ptr->s32_8;
        object_ptr->s32_8 = offset + (-1);
        if (offset == 1)
        {
          GT_LOAD_FN(Vcall_00084c18_2, GT_LOAD_P(Vtable_00084c18_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
        }
      }
      delta = delta + 1;
      if (state == delta)
        break;
      offset = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_00084c18_object, object->ptr_0);
    }

  }
  return;
}
