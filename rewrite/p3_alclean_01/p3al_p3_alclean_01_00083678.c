/* GT PSP EBOOT 0x00083678 - leaf helper */
#include "p3_alclean_01.h"
void p3al_p3_alclean_01_00083678(Arg0Object_82920b *object, u32 value2, Arg2Object_c85382 *object3)
{
  Frame_00083678 frame;
  LocalView_p3_alclean_01_00083678_ptr *object_ptr;
  s32 state;
  s32 offset;
  u32 result;
  s32 delta;
  LocalView_p3_alclean_01_00083678_obj2 *cursor;
  if ((object3 != 0) && ((state = GT_LOAD_FN(Vcall_00083678_3, GT_LOAD_P(Vtable_00083678_object, object->ptr_0)->ptr_24)(object, gt_ptr_from_u32(value2), object3), 0 < state)))
  {
    delta = 0;
    (void) offset;
    while (1)
    {
      GT_LOAD_FN(Vcall_00083678_4, GT_LOAD_P(Vtable_00083678_object, object->ptr_0)->ptr_28)(&frame.slot_30, object, delta);
      if (GT_LOAD_P(LocalView_p3_alclean_01_00083678_obj1, frame.slot_30) != 0)
      {
        offset = GT_LOAD_FN(Vcall_00083678_5, GT_LOAD_P(Vtable_00083678_object3, object3->ptr_0)->ptr_20)(object3, delta);
        result = GT_LOAD_FN(Vcall_00083678_6, GT_LOAD_P(Vtable_00083678_object3, object3->ptr_0)->ptr_24)(object3, delta);
        if (offset != 0)
        {
          GT_LOAD_FN(Vcall_00083678_1, GT_LOAD_P(Vtable_00083678_obj1, GT_LOAD_P(LocalView_p3_alclean_01_00083678_obj1, frame.slot_30)->ptr_0)->ptr_c)(GT_LOAD_P(LocalView_p3_alclean_01_00083678_obj1, frame.slot_30), value2, offset, result);
        }
      }
      object_ptr = (void *) GT_LOAD_P(LocalView_p3_alclean_01_00083678_obj2, frame.slot_2c);
      if ((GT_LOAD_P(LocalView_p3_alclean_01_00083678_obj2, frame.slot_2c) != 0) && ((cursor = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p3_alclean_01_00083678_obj2, frame.slot_2c))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p3_alclean_01_00083678_obj2, frame.slot_2c))[1], (void *) ((void *) (((void *) cursor) + (-1)))), cursor == ((void *) 1))))
      {
        GT_LOAD_FN(Vcall_00083678_2, GT_LOAD_P(Vtable_00083678_obj2, GT_LOAD_P(LocalView_p3_alclean_01_00083678_obj2, frame.slot_2c)->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p3_alclean_01_00083678_obj2, frame.slot_2c));
        offset = object_ptr->s32_8;
        object_ptr->s32_8 = offset + (-1);
        if (offset == 1)
        {
          GT_LOAD_FN(Vcall_00083678_2, GT_LOAD_P(Vtable_00083678_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
        }
      }
      delta = delta + 1;
      if (state == delta)
        break;
      (void) offset;
    }

  }
  return;
}
