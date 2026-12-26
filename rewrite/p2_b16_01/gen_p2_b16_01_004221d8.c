/* GT PSP EBOOT 0x004221d8 - leaf helper */
#include "p2_b16_01.h"
u32 gen_p2_b16_01_004221d8(void *value, u32 value2, u32 value3)
{
  Frame_004221d8 frame;
  LocalView_p2_b16_01_004221d8_ptr *object_ptr;
  object_ptr = FUN_00257c20(0x18, 4);
  FUN_00282bdc(object_ptr, value2);
  GT_STORE_P(object_ptr->ptr_0 , gen_tbl_004d0080);
  object_ptr->u32_14 = value3;
  GT_STORE_P(frame.slot_30 , object_ptr);
  thunk_FUN_6c6e_00259414(frame.slot_2c, &frame.slot_30);
  FUN_002785c8(value, frame.slot_2c);
  return FUN_002579ec(frame.slot_2c);
}
