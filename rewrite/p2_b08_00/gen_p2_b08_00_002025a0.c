/* GT PSP EBOOT 0x002025a0 - leaf helper */
#include "p2_b08_00.h"
void gen_p2_b08_00_002025a0(Arg0Object_75e72b *object)
{
  Frame_002025a0 frame;
  u32 result;
  FUN_001d4e2c(object);
  GT_STORE_P(object->ptr_0 , gen_tbl_004c31a0);
  GT_STORE_P(object->ptr_38 , gen_tbl_004c338c);
  object->u32_a8 = 0;
  object->u32_ac = 0;
  object->u32_b0 = 0;
  result = FUN_2dd3_00257c20(0, 4);
  object->u32_a8 = result;
  object->u32_ac = result;
  object->u32_b0 = result;
  FUN_001d36a8(frame.slot_80);
  frame.slot_30 = 0xffffffff;
  frame.slot_50 = 0xffffffff;
  frame.slot_40 = 0x3f800000;
  GT_STORE_P(frame.slot_80[0] , gen_tbl_004cbf88);
  frame.slot_54 = 0x3f800000;
  frame.slot_58 = 0x3f800000;
  frame.slot_5c = 0x3f800000;
  frame.slot_60 = 0x3f800000;
  frame.slot_34 = 0x3f800000;
  frame.slot_38 = 0x3f800000;
  frame.slot_3c = 0x3f800000;
  FUN_003e38e8(result, 0, frame.slot_80, frame.slot_90);
  GT_STORE_P(frame.slot_80[0] , gen_tbl_004cbf88);
  FUN_001d2684(frame.slot_80);
  object->u32_ac = object->u32_a8;
  object->u32_b4 = 0;
  return;
}
