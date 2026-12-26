/* GT PSP EBOOT 0x001f5578 - leaf helper */
#include "b07_proj_03.h"
void gen_b07_proj_03_001f5578(Arg0Object_75e72b *object)
{
  Frame_001f5578 frame;
  u32 result;
  FUN_001d4e2c(object);
  GT_STORE_P(object->ptr_0 , gen_tbl_004c3c38);
  GT_STORE_P(object->ptr_38 , gen_tbl_004c3e24);
  object->u32_a8 = 0;
  object->u32_ac = 0;
  object->u32_b0 = 0;
  result = FUN_2dd3_00257c20(0, 4);
  object->u32_a8 = result;
  object->u32_ac = result;
  object->u32_b0 = result;
  FUN_001d36a8(frame.slot_6c);
  GT_STORE_P(frame.slot_6c[0] , gen_tbl_004cbc90);
  FUN_001f609c(frame.slot_4c);
  FUN_001f609c(frame.slot_3c);
  FUN_003e434c(result, 0, frame.slot_6c, frame.slot_70);
  GT_STORE_P(frame.slot_6c[0] , gen_tbl_004cbc90);
  FUN_001f5b74(frame.slot_3c);
  FUN_001f5b74(frame.slot_4c);
  FUN_001d2684(frame.slot_6c);
  object->u32_ac = object->u32_a8;
  object->u32_b4 = 0;
  return;
}
