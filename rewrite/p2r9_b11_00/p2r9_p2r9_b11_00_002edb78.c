/* GT PSP EBOOT 0x002edb78 - leaf helper */
#include "p2r9_b11_00.h"
void p2r9_p2r9_b11_00_002edb78(u32 value, Arg1Object_7cdaae *object2, u32 value3, u8 value4, u8 value5)
{
  Frame_002edb78 frame;
  LocalView_p2r9_b11_00_002edb78_ptr *object_ptr;
  s32 offset;
  LocalView_p2r9_b11_00_002edb78_obj1 *cursor;
  GT_STORE_P(frame.slot_1c , GT_LOAD_P(void, object2->voidptr_4));
  frame.slot_20 = object2->u32_0;
  if (GT_LOAD_P(LocalView_p2r9_b11_00_002edb78_obj1, frame.slot_1c) != 0)
  {
    ((u32 *) GT_LOAD_P(LocalView_p2r9_b11_00_002edb78_obj1, frame.slot_1c))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9_b11_00_002edb78_obj1, frame.slot_1c))[1] + 1;
  }
  FUN_95cc_002ed88c(value, &frame.slot_20, value3, 0, value4, value5);
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9_b11_00_002edb78_obj1, frame.slot_1c);
  if ((GT_LOAD_P(LocalView_p2r9_b11_00_002edb78_obj1, frame.slot_1c) != 0) && ((cursor = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9_b11_00_002edb78_obj1, frame.slot_1c))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9_b11_00_002edb78_obj1, frame.slot_1c))[1], (void *) ((void *) (((void *) cursor) + (-1)))), cursor == ((void *) 1))))
  {
    GT_LOAD_FN(Vcall_002edb78_1, GT_LOAD_P(Vtable_002edb78_obj1, GT_LOAD_P(LocalView_p2r9_b11_00_002edb78_obj1, frame.slot_1c)->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9_b11_00_002edb78_obj1, frame.slot_1c));
    offset = object_ptr->s32_8;
    object_ptr->s32_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_002edb78_1, GT_LOAD_P(Vtable_002edb78_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
    }
  }
  return;
}
