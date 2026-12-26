/* GT PSP EBOOT 0x000f845c - leaf helper */
#include "p2r9s_b03_00.h"
void p2r9s_p2r9s_b03_00_000f845c(Arg0Object_582930 *object, u32 value2, u32 value3, void *value4, u32 value5, float fvalue6, float fvalue7, float fvalue8)
{
  Frame_000f845c frame;
  void *cursor;
  FnPtr_000f845c_ptr word;
  LocalView_p2r9s_b03_00_000f845c_ptr2 *object_ptr;
  GT_LOAD_FN(Vcall_000f845c_2, GT_LOAD_P(Vtable_000f845c_object, object->ptr_0)->ptr_38)(&frame.slot_18, object, gt_ptr_from_u32(value3), value4, gt_ptr_from_u32(value5), fvalue6, fvalue7, fvalue8);
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b03_00_000f845c_ptr2, frame.slot_14);
  if ((GT_LOAD_P(LocalView_p2r9s_b03_00_NestedView_000f845c_1, frame.slot_18) != 0) && (GT_LOAD_P(LocalView_p2r9s_b03_00_NestedView_000f845c_2, GT_LOAD_P(LocalView_p2r9s_b03_00_NestedView_000f845c_1, frame.slot_18)->ptr_4)->s32_2c == 0))
  {
    cursor = (void *) FUN_001024d8((LocalView_p2r9s_b03_00_NestedView_000f845c_1 *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b03_00_NestedView_000f845c_1, frame.slot_18)) + 52), value2, value3, value4, (LocalView_p2r9s_b03_00_NestedView_000f845c_1 *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b03_00_NestedView_000f845c_1, frame.slot_18)) + 108), GT_LOAD_P(LocalView_p2r9s_b03_00_NestedView_000f845c_1, frame.slot_18)->u8_30);
    object_ptr = (void *) GT_LOAD_P(void, gen_ptr_004fbaac);
    if (cursor == 0)
    {
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b03_00_000f845c_ptr2, frame.slot_14);
    }
    else
    {
      word = (FnPtr_000f845c_ptr) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_000f845c_ptr, GT_LOAD_P(Vtable_000f845c_gen_ptr_004fbaac, ((LocalView_p2r9s_b03_00_000f845c_gen_ptr_004fbaac *) GT_LOAD_P(void, gen_ptr_004fbaac))->ptr_0)->ptr_1c));
      GT_STORE_P(frame.slot_20 , (void *) GT_LOAD_P(LocalView_p2r9s_b03_00_NestedView_000f845c_1, frame.slot_18));
      GT_STORE_P(frame.slot_1c , (void *) GT_LOAD_P(LocalView_p2r9s_b03_00_000f845c_ptr2, frame.slot_14));
      if (GT_LOAD_P(LocalView_p2r9s_b03_00_000f845c_ptr2, frame.slot_14) != 0)
      {
        ((u32 *) GT_LOAD_P(LocalView_p2r9s_b03_00_000f845c_ptr2, frame.slot_14))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9s_b03_00_000f845c_ptr2, frame.slot_14))[1] + 1;
      }
      (*word)(object_ptr, &frame.slot_20);
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b03_00_000f845c_ptr2, frame.slot_1c);
      if (GT_LOAD_P(LocalView_p2r9s_b03_00_000f845c_ptr2, frame.slot_1c) != 0)
      {
        cursor = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b03_00_000f845c_ptr2, frame.slot_1c))[1]);
        GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9s_b03_00_000f845c_ptr2, frame.slot_1c))[1], (void *) (cursor + (-1)));
        if (cursor != ((void *) ((__INTPTR_TYPE__) 1)))
        {
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b03_00_000f845c_ptr2, frame.slot_14);
          goto label_1;
        }
        GT_LOAD_FN(Vcall_000f845c_1, GT_LOAD_P(Vtable_000f845c_obj1, ((LocalView_p2r9s_b03_00_000f845c_obj1 *) GT_LOAD_P(LocalView_p2r9s_b03_00_000f845c_ptr2, frame.slot_1c))->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9s_b03_00_000f845c_ptr2, frame.slot_1c));
        cursor = (void *) GT_LOAD_P(void, object_ptr->voidptr_8);
        GT_STORE_P(object_ptr->ptr_8 , (void *) (cursor + (-1)));
        if (cursor != ((void *) ((__INTPTR_TYPE__) 1)))
        {
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b03_00_000f845c_ptr2, frame.slot_14);
          goto label_1;
        }
        GT_LOAD_FN(Vcall_000f845c_1, GT_LOAD_P(Vtable_000f845c_ptr2, object_ptr->ptr_0)->ptr_c)(object_ptr);
      }
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b03_00_000f845c_ptr2, frame.slot_14);
    }
  }
  label_1:
  if ((object_ptr != 0) && ((cursor = (void *) GT_LOAD_P(void, object_ptr->voidptr_4), GT_STORE_P(object_ptr->ptr_4 , (void *) (cursor + (-1))), cursor == ((void *) ((__INTPTR_TYPE__) 1)))))
  {
    GT_LOAD_FN(Vcall_000f845c_1, GT_LOAD_P(Vtable_000f845c_ptr2, object_ptr->ptr_0)->ptr_8)(object_ptr);
    cursor = (void *) GT_LOAD_P(void, object_ptr->voidptr_8);
    GT_STORE_P(object_ptr->ptr_8 , (void *) (cursor + (-1)));
    if (cursor == ((void *) ((__INTPTR_TYPE__) 1)))
    {
      GT_LOAD_FN(Vcall_000f845c_1, GT_LOAD_P(Vtable_000f845c_ptr2, object_ptr->ptr_0)->ptr_c)(object_ptr);
    }
  }

  return;
}
