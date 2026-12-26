/* GT PSP EBOOT 0x000663a4 - leaf helper */
#include "p3_alclean_00.h"
void p3al_p3_alclean_00_000663a4(Arg0Object_9266ff *value, Arg1Object_7cdaae *object2)
{
  Frame_000663a4 frame;
  LocalView_p3_alclean_00_000663a4_ptr *object_ptr;
  s32 offset;
  LocalView_p3_alclean_00_000663a4_obj1 *cursor;
  offset = value->s32_4;
  GT_STORE_P(frame.slot_1c , GT_LOAD_P(void, object2->voidptr_4));
  frame.slot_20 = object2->u32_0;
  if (GT_LOAD_P(LocalView_p3_alclean_00_000663a4_obj1, frame.slot_1c) != 0)
  {
    ((u32 *) GT_LOAD_P(LocalView_p3_alclean_00_000663a4_obj1, frame.slot_1c))[1] = ((u32 *) GT_LOAD_P(LocalView_p3_alclean_00_000663a4_obj1, frame.slot_1c))[1] + 1;
  }
  FUN_00067b40(offset + 0x4238, &frame.slot_20);
  object_ptr = (void *) GT_LOAD_P(LocalView_p3_alclean_00_000663a4_obj1, frame.slot_1c);
  if ((GT_LOAD_P(LocalView_p3_alclean_00_000663a4_obj1, frame.slot_1c) != 0) && ((cursor = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p3_alclean_00_000663a4_obj1, frame.slot_1c))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p3_alclean_00_000663a4_obj1, frame.slot_1c))[1], (void *) ((void *) (((void *) cursor) + (-1)))), cursor == ((void *) 1))))
  {
    GT_LOAD_FN(Vcall_000663a4_1, GT_LOAD_P(Vtable_000663a4_obj1, GT_LOAD_P(LocalView_p3_alclean_00_000663a4_obj1, frame.slot_1c)->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p3_alclean_00_000663a4_obj1, frame.slot_1c));
    offset = object_ptr->s32_8;
    object_ptr->s32_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_000663a4_1, GT_LOAD_P(Vtable_000663a4_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
    }
  }
  return;
}
