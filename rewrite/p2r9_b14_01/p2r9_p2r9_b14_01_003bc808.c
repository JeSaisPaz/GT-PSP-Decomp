/* GT PSP EBOOT 0x003bc808 - leaf helper */
#include "p2r9_b14_01.h"
void p2r9_p2r9_b14_01_003bc808(u32 value, void *value2, u32 value3, void *value4, u32 value5, Arg5Object_7cdaae *object6)
{
  Frame_003bc808 frame;
  LocalView_p2r9_b14_01_003bc808_ptr *object_ptr;
  s32 offset;
  LocalView_p2r9_b14_01_003bc808_obj1 *cursor;
  GT_STORE_P(frame.slot_1c , GT_LOAD_P(void, object6->voidptr_4));
  frame.slot_20 = object6->u32_0;
  if (GT_LOAD_P(LocalView_p2r9_b14_01_003bc808_obj1, frame.slot_1c) != 0)
  {
    ((u32 *) GT_LOAD_P(LocalView_p2r9_b14_01_003bc808_obj1, frame.slot_1c))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9_b14_01_003bc808_obj1, frame.slot_1c))[1] + 1;
  }
  FUN_0015d928(value2, value3, gt_u32_from_ptr((const void *)gen_func_000f82fc), value, value4, value5, &frame.slot_20);
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9_b14_01_003bc808_obj1, frame.slot_1c);
  if ((GT_LOAD_P(LocalView_p2r9_b14_01_003bc808_obj1, frame.slot_1c) != 0) && ((cursor = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9_b14_01_003bc808_obj1, frame.slot_1c))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9_b14_01_003bc808_obj1, frame.slot_1c))[1], (void *) ((void *) (((void *) cursor) + (-1)))), cursor == ((void *) 1))))
  {
    GT_LOAD_FN(Vcall_003bc808_1, GT_LOAD_P(Vtable_003bc808_obj1, GT_LOAD_P(LocalView_p2r9_b14_01_003bc808_obj1, frame.slot_1c)->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9_b14_01_003bc808_obj1, frame.slot_1c));
    offset = object_ptr->s32_8;
    object_ptr->s32_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_003bc808_1, GT_LOAD_P(Vtable_003bc808_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
    }
  }
  return;
}
