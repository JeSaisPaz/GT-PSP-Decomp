/* GT PSP EBOOT 0x003e049c - leaf helper */
#include "p2r7_b15_00.h"
void p2r7_p2r7_b15_00_003e049c(Arg0Object_9d5ac1 *object, u32 value2, u32 value3, u32 value4)
{
  Frame_003e049c frame;
  void *cursor;
  LocalView_p2r7_b15_00_003e049c_ptr *object_ptr;
  (void) value2;
  FUN_003e03b0(frame.slot_30, gt_ptr_from_u32(value2));
  cursor = FUN_0035e344(0x6c);
  FUN_0015e918(cursor, frame.slot_30, value3, value4);
  GT_STORE_P(object->ptr_0 , cursor);
  object_ptr = FUN_0035e344(0x10);
  object_ptr->u32_4 = 1;
  GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004c2940);
  object_ptr->u32_8 = 1;
  GT_STORE_P(object_ptr->ptr_c , cursor);
  GT_STORE_P(object->ptr_4 , object_ptr);
  if ((object_ptr == 0) && (cursor != 0))
  {
    FUN_0015ea20(cursor, cursor);
    FUN_00360654(cursor);
  }
  FUN_0038a380(&object->ptr_4, cursor, cursor);
  if ((GT_LOAD_P(LocalView_p2r7_b15_00_003e049c_obj1, frame.slot_2c) != 0) && ((cursor = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r7_b15_00_003e049c_obj1, frame.slot_2c))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r7_b15_00_003e049c_obj1, frame.slot_2c))[1], (void *) (cursor + (-1))), cursor == ((void *) 1))))
  {
    GT_LOAD_FN(Vcall_003e049c_1, GT_LOAD_P(Vtable_003e049c_obj1, GT_LOAD_P(LocalView_p2r7_b15_00_003e049c_obj1, frame.slot_2c)->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r7_b15_00_003e049c_obj1, frame.slot_2c));
    cursor = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r7_b15_00_003e049c_obj1, frame.slot_2c))[2]);
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r7_b15_00_003e049c_obj1, frame.slot_2c))[2], (void *) (cursor + (-1)));
    if (cursor == ((void *) 1))
    {
      GT_LOAD_FN(Vcall_003e049c_1, GT_LOAD_P(Vtable_003e049c_obj1, GT_LOAD_P(LocalView_p2r7_b15_00_003e049c_obj1, frame.slot_2c)->ptr_0)->ptr_c)(GT_LOAD_P(LocalView_p2r7_b15_00_003e049c_obj1, frame.slot_2c));
    }
  }
  return;
}
