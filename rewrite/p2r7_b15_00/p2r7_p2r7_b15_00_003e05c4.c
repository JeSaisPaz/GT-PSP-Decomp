/* GT PSP EBOOT 0x003e05c4 - leaf helper */
#include "p2r7_b15_00.h"
void p2r7_p2r7_b15_00_003e05c4(Arg0Object_1b9797 *object, u32 value2, u32 value3)
{
  Frame_003e05c4 frame;
  LocalView_p2r7_b15_00_003e05c4_ptr *object_ptr;
  u32 result;
  void *cursor;
  (void) value2;
  FUN_003e03b0(frame.slot_20, gt_ptr_from_u32(value2));
  FUN_6c6e_003e03b0(object, frame.slot_20);
  FUN_00328958(((void *) object) + 8, object->u32_0, value3);
  result = FUN_192f_003291a8(((void *) object) + 8);
  object->u32_68 = result;
  FUN_00324d34(((void *) object) + 0x6c);
  if ((GT_LOAD_P(LocalView_p2r7_b15_00_003e05c4_obj1, frame.slot_1c) != 0) && ((cursor = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r7_b15_00_003e05c4_obj1, frame.slot_1c))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r7_b15_00_003e05c4_obj1, frame.slot_1c))[1], (void *) (cursor + (-1))), cursor == ((void *) 1))))
  {
    GT_LOAD_FN(Vcall_003e05c4_1, GT_LOAD_P(Vtable_003e05c4_obj1, GT_LOAD_P(LocalView_p2r7_b15_00_003e05c4_obj1, frame.slot_1c)->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r7_b15_00_003e05c4_obj1, frame.slot_1c));
    cursor = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r7_b15_00_003e05c4_obj1, frame.slot_1c))[2]);
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r7_b15_00_003e05c4_obj1, frame.slot_1c))[2], (void *) (cursor + (-1)));
    if (cursor == ((void *) 1))
    {
      GT_LOAD_FN(Vcall_003e05c4_1, GT_LOAD_P(Vtable_003e05c4_obj1, GT_LOAD_P(LocalView_p2r7_b15_00_003e05c4_obj1, frame.slot_1c)->ptr_0)->ptr_c)(GT_LOAD_P(LocalView_p2r7_b15_00_003e05c4_obj1, frame.slot_1c));
    }
  }
  object_ptr = ((void *) object) + 0x98;
  GT_STORE_P(object_ptr->ptr_0 , object_ptr);
  GT_STORE_P(object->ptr_9c , object_ptr);
  return;
}
