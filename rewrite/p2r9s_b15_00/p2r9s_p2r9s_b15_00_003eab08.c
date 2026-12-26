/* GT PSP EBOOT 0x003eab08 - leaf helper */
#include "p2r9s_b15_00.h"
void p2r9s_p2r9s_b15_00_003eab08(void *value, u32 value2, u32 value3, u32 value4, u32 value5)
{
  Frame_003eab08 frame;
  LocalView_p2r9s_b15_00_003eab08_ptr *object_ptr;
  (void) value2;
  (void) value3;
  (void) value4;
  FUN_00265b3c(frame.slot_28, gt_ptr_from_u32(value2));
  object_ptr = (void *) FUN_00257c20(0x18, 4);
  FUN_00294220(object_ptr, frame.slot_28);
  GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004ca118);
  object_ptr->u32_14 = value5;
  FUN_00265d68(frame.slot_28);
  GT_STORE_P(frame.slot_30 , (void *) object_ptr);
  thunk_FUN_00257ab8(frame.slot_2c, &frame.slot_30);
  FUN_002785c8(value, frame.slot_2c);
  FUN_002579ec(frame.slot_2c);
  return;
}
