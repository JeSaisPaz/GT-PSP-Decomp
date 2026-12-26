/* GT PSP EBOOT 0x003a89ec - leaf helper */
#include "p2r9_b14_01.h"
void p2r9_p2r9_b14_01_003a89ec(u32 value, void *value2, u32 value3, u32 value4, void *value5, u32 value6, u32 value7, Arg7Object_7cdaae *object8)
{
  Frame_003a89ec frame;
  LocalView_p2r9_b14_01_003a89ec_ptr *object_ptr;
  s32 offset;
  LocalView_p2r9_b14_01_003a89ec_obj1 *cursor;
  GT_STORE_P(frame.slot_1c , GT_LOAD_P(void, object8->voidptr_4));
  frame.slot_20 = object8->u32_0;
  if (GT_LOAD_P(LocalView_p2r9_b14_01_003a89ec_obj1, frame.slot_1c) != 0)
  {
    ((u32 *) GT_LOAD_P(LocalView_p2r9_b14_01_003a89ec_obj1, frame.slot_1c))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9_b14_01_003a89ec_obj1, frame.slot_1c))[1] + 1;
  }
  FUN_0015def0(value2, value3, value4, value5, gt_u32_from_ptr((const void *)gen_func_000976b0), value, value6, value7, &frame.slot_20);
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9_b14_01_003a89ec_obj1, frame.slot_1c);
  if ((GT_LOAD_P(LocalView_p2r9_b14_01_003a89ec_obj1, frame.slot_1c) != 0) && ((cursor = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9_b14_01_003a89ec_obj1, frame.slot_1c))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9_b14_01_003a89ec_obj1, frame.slot_1c))[1], (void *) ((void *) (((void *) cursor) + (-1)))), cursor == ((void *) 1))))
  {
    GT_LOAD_FN(Vcall_003a89ec_1, GT_LOAD_P(Vtable_003a89ec_obj1, GT_LOAD_P(LocalView_p2r9_b14_01_003a89ec_obj1, frame.slot_1c)->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r9_b14_01_003a89ec_obj1, frame.slot_1c));
    offset = object_ptr->s32_8;
    object_ptr->s32_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_003a89ec_1, GT_LOAD_P(Vtable_003a89ec_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
    }
  }
  return;
}
