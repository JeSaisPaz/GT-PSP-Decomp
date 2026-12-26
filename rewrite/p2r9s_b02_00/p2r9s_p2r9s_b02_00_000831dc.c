/* GT PSP EBOOT 0x000831dc - leaf helper */
#include "p2r9s_b02_00.h"
void p2r9s_p2r9s_b02_00_000831dc(Arg0Object_7ef3ea *object, u32 value2, Arg2Object_974542 *object3, Arg3Object_d536a9 *object4, u32 value5, float fvalue6, float fvalue7, float fvalue8)
{
  (void) value5;
  (void) fvalue6;
  (void) fvalue7;
  (void) fvalue8;
  Frame_000831dc frame;
  void *aux_ptr;
  void *cursor;
  LocalView_p2r9s_b02_00_000831dc_ptr *object_ptr;
  void *scan_ptr;
  FnPtr_000831dc_ptr2 word;
  void *walk_ptr;
  if (((object3 != 0) && (object4 != 0)) && ((aux_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_000831dc_3, GT_LOAD_P(Vtable_000831dc_object, object->ptr_0)->ptr_24)(object)), aux_ptr != 0)))
  {
    walk_ptr = 0;
    (void) cursor;
    while (1)
    {
      GT_LOAD_FN(Vcall_000831dc_4, GT_LOAD_P(Vtable_000831dc_object, object->ptr_0)->ptr_28)(&frame.slot_50, object, walk_ptr);
      if (GT_LOAD_P(LocalView_p2r9s_b02_00_000831dc_obj2, frame.slot_50) != 0)
      {
        object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_000831dc_5, GT_LOAD_P(Vtable_000831dc_object3, object3->ptr_0)->ptr_18)(object3, walk_ptr));
        cursor = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_000831dc_6, GT_LOAD_P(Vtable_000831dc_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr, 0, 0));
        if ((cursor != 0) && ((cursor = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_000831dc_7, GT_LOAD_P(Vtable_000831dc_ptr, object_ptr->ptr_0)->ptr_10)(object_ptr)), cursor != 0)))
        {
          cursor = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_000831dc_5, GT_LOAD_P(Vtable_000831dc_object3, object3->ptr_0)->ptr_20)(object3, walk_ptr));
          frame.slot_38 = GT_LOAD_FN(Vcall_000831dc_5, GT_LOAD_P(Vtable_000831dc_object3, object3->ptr_0)->ptr_24)(object3, walk_ptr);
          if (cursor != 0)
          {
            frame.slot_40 = 0;
            scan_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_000831dc_7, GT_LOAD_P(Vtable_000831dc_object4, object4->ptr_0)->ptr_64)(object4));
            object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b02_00_000831dc_ptr, object->ptr_24);
            frame.slot_3c = (u32) (walk_ptr == scan_ptr);
            if (object_ptr != 0)
            {
              GT_LOAD_FN(Vcall_000831dc_6, GT_LOAD_P(Vtable_000831dc_ptr, object_ptr->ptr_0)->ptr_c)(&frame.slot_58, object_ptr, walk_ptr);
              object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b02_00_000831dc_ptr, frame.slot_54);
              frame.slot_40 = frame.slot_58;
              if ((GT_LOAD_P(LocalView_p2r9s_b02_00_000831dc_ptr, frame.slot_54) != 0) && ((scan_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b02_00_000831dc_ptr, frame.slot_54))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b02_00_000831dc_ptr, frame.slot_54))[1], (void *) (scan_ptr + (-1))), scan_ptr == ((void *) ((__INTPTR_TYPE__) 1)))))
              {
                GT_LOAD_FN(Vcall_000831dc_1, GT_LOAD_P(Vtable_000831dc_obj1, ((LocalView_p2r9s_b02_00_000831dc_obj1 *) GT_LOAD_P(LocalView_p2r9s_b02_00_000831dc_ptr, frame.slot_54))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9s_b02_00_000831dc_ptr, frame.slot_54));
                scan_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_8);
                GT_STORE_P(object_ptr->ptr_8 , (void *) (scan_ptr + (-1)));
                if (scan_ptr == ((void *) ((__INTPTR_TYPE__) 1)))
                {
                  GT_LOAD_FN(Vcall_000831dc_6, GT_LOAD_P(Vtable_000831dc_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr, 0, 0);
                }
              }
            }
            GT_LOAD_FN(Vcall_000831dc_2, GT_LOAD_P(Vtable_000831dc_obj2, GT_LOAD_P(LocalView_p2r9s_b02_00_000831dc_obj2, frame.slot_50)->ptr_0)->ptr_10)(GT_LOAD_P(LocalView_p2r9s_b02_00_000831dc_obj2, frame.slot_50), value2, cursor, frame.slot_38, object4, frame.slot_40, frame.slot_3c);
            object_ptr = (void *) GT_LOAD_P(void, gen_ptr_004fbaac);
            word = (FnPtr_000831dc_ptr2) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_000831dc_ptr2, GT_LOAD_P(Vtable_000831dc_gen_ptr_004fbaac, ((LocalView_p2r9s_b02_00_000831dc_gen_ptr_004fbaac *) GT_LOAD_P(void, gen_ptr_004fbaac))->ptr_0)->ptr_1c));
            GT_STORE_P(frame.slot_60 , (void *) GT_LOAD_P(LocalView_p2r9s_b02_00_000831dc_obj2, frame.slot_50));
            GT_STORE_P(frame.slot_5c , (void *) GT_LOAD_P(LocalView_p2r9s_b02_00_000831dc_ptr, frame.slot_4c));
            if (GT_LOAD_P(LocalView_p2r9s_b02_00_000831dc_ptr, frame.slot_4c) != 0)
            {
              ((u32 *) GT_LOAD_P(LocalView_p2r9s_b02_00_000831dc_ptr, frame.slot_4c))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9s_b02_00_000831dc_ptr, frame.slot_4c))[1] + 1;
            }
            (*word)(object_ptr, &frame.slot_60);
            object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b02_00_000831dc_ptr, frame.slot_5c);
            if ((GT_LOAD_P(LocalView_p2r9s_b02_00_000831dc_ptr, frame.slot_5c) != 0) && ((cursor = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b02_00_000831dc_ptr, frame.slot_5c))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b02_00_000831dc_ptr, frame.slot_5c))[1], (void *) (cursor + (-1))), cursor == ((void *) ((__INTPTR_TYPE__) 1)))))
            {
              GT_LOAD_FN(Vcall_000831dc_1, GT_LOAD_P(Vtable_000831dc_obj3, ((LocalView_p2r9s_b02_00_000831dc_obj3 *) GT_LOAD_P(LocalView_p2r9s_b02_00_000831dc_ptr, frame.slot_5c))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9s_b02_00_000831dc_ptr, frame.slot_5c));
              cursor = (void *) GT_LOAD_P(void, object_ptr->voidptr_8);
              GT_STORE_P(object_ptr->ptr_8 , (void *) (cursor + (-1)));
              if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
              {
                GT_LOAD_FN(Vcall_000831dc_6, GT_LOAD_P(Vtable_000831dc_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr, 0, 0);
              }
            }
          }
        }
      }
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b02_00_000831dc_ptr, frame.slot_4c);
      if ((GT_LOAD_P(LocalView_p2r9s_b02_00_000831dc_ptr, frame.slot_4c) != 0) && ((cursor = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b02_00_000831dc_ptr, frame.slot_4c))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b02_00_000831dc_ptr, frame.slot_4c))[1], (void *) (cursor + (-1))), cursor == ((void *) ((__INTPTR_TYPE__) 1)))))
      {
        GT_LOAD_FN(Vcall_000831dc_1, GT_LOAD_P(Vtable_000831dc_obj4, ((LocalView_p2r9s_b02_00_000831dc_obj4 *) GT_LOAD_P(LocalView_p2r9s_b02_00_000831dc_ptr, frame.slot_4c))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9s_b02_00_000831dc_ptr, frame.slot_4c));
        cursor = (void *) GT_LOAD_P(void, object_ptr->voidptr_8);
        GT_STORE_P(object_ptr->ptr_8 , (void *) (cursor + (-1)));
        if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
        {
          GT_LOAD_FN(Vcall_000831dc_6, GT_LOAD_P(Vtable_000831dc_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr, 0, 0);
        }
      }
      walk_ptr = walk_ptr + 1;
      if (aux_ptr == walk_ptr)
        break;
      (void) cursor;
    }

  }
  return;
}
