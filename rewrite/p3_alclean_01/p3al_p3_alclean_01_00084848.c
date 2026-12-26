/* GT PSP EBOOT 0x00084848 - leaf helper */
#include "p3_alclean_01.h"
void p3al_p3_alclean_01_00084848(Arg0Object_d1631f *object, u32 value2, Arg2Object_63ddfc *object3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9)
{
  Frame_00084848 frame;
  LocalView_p3_alclean_01_00084848_ptr *object_ptr;
  s32 state;
  s32 offset;
  s32 delta;
  LocalView_p3_alclean_01_00084848_obj2 *cursor;
  if ((object3 != 0) && ((state = GT_LOAD_FN(Vcall_00084848_3, GT_LOAD_P(Vtable_00084848_object, object->ptr_0)->ptr_24)(object, gt_ptr_from_u32(value2), object3, value4, gt_ptr_from_u32(value5), value6, fvalue7, fvalue8, fvalue9), 0 < state)))
  {
    delta = 0;
    offset = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_00084848_object, object->ptr_0);
    while (1)
    {
      GT_LOAD_FN(Vcall_00084848_4, GT_LOAD_P(Vtable_00084848_object, object->ptr_0)->ptr_28)(&frame.slot_30, object, delta);
      if ((GT_LOAD_P(LocalView_p3_alclean_01_00084848_obj1, frame.slot_30) != 0) && ((offset = GT_LOAD_FN(Vcall_00084848_5, GT_LOAD_P(Vtable_00084848_object3, object3->ptr_0)->ptr_1c)(object3, delta), offset != 0)))
      {
        GT_LOAD_FN(Vcall_00084848_1, GT_LOAD_P(Vtable_00084848_obj1, GT_LOAD_P(LocalView_p3_alclean_01_00084848_obj1, frame.slot_30)->ptr_0)->ptr_c)(GT_LOAD_P(LocalView_p3_alclean_01_00084848_obj1, frame.slot_30), value2, offset);
      }
      object_ptr = (void *) GT_LOAD_P(LocalView_p3_alclean_01_00084848_obj2, frame.slot_2c);
      if ((GT_LOAD_P(LocalView_p3_alclean_01_00084848_obj2, frame.slot_2c) != 0) && ((cursor = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p3_alclean_01_00084848_obj2, frame.slot_2c))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p3_alclean_01_00084848_obj2, frame.slot_2c))[1], (void *) ((void *) (((void *) cursor) + (-1)))), cursor == ((void *) 1))))
      {
        GT_LOAD_FN(Vcall_00084848_2, GT_LOAD_P(Vtable_00084848_obj2, GT_LOAD_P(LocalView_p3_alclean_01_00084848_obj2, frame.slot_2c)->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p3_alclean_01_00084848_obj2, frame.slot_2c));
        offset = object_ptr->s32_8;
        object_ptr->s32_8 = offset + (-1);
        if (offset == 1)
        {
          GT_LOAD_FN(Vcall_00084848_2, GT_LOAD_P(Vtable_00084848_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
        }
      }
      delta = delta + 1;
      if (state == delta)
        break;
      offset = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_00084848_object, object->ptr_0);
    }

  }
  return;
}
