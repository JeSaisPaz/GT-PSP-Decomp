/* GT PSP EBOOT 0x0041b404 - leaf helper */
#include "p2_b16_00.h"
u32 gen_p2_b16_00_0041b404(void *value, u32 value2, Arg3Object_cd63f9 *object3, Arg3Object_cd63f9 *object4)
{
  Frame_0041b404 frame;
  LocalView_p2_b16_00_0041b404_ptr *object_ptr;
  u32 word;
  u32 data_word;
  u32 field_value;
  u32 raw_word;
  raw_word = object4->u32_0;
  field_value = object3->u32_0;
  data_word = object4->u32_4;
  word = object3->u32_4;
  object_ptr = FUN_00257c20(0x24, 4);
  FUN_0027c214(object_ptr, value2);
  GT_STORE_P(object_ptr->ptr_0 , gen_tbl_004ce600);
  object_ptr->u32_18 = word;
  object_ptr->u32_14 = field_value;
  object_ptr->u32_20 = data_word;
  object_ptr->u32_1c = raw_word;
  GT_STORE_P(frame.slot_30 , object_ptr);
  thunk_FUN_6c6e_00259414(frame.slot_2c, &frame.slot_30);
  FUN_002785c8(value, frame.slot_2c);
  return FUN_002579ec(frame.slot_2c);
}
