/* GT PSP EBOOT 0x00171a54 - leaf helper */
#include "b05_ui_01.h"
void gen_b05_ui_01_00171a54(Arg0Object_75e72b *object)
{
  Frame_00171a54 frame;
  u32 result;
  FUN_001d4e2c(object);
  GT_STORE_P(object->ptr_0 , gen_tbl_004c8f88);
  GT_STORE_P(object->ptr_38 , gen_tbl_004c9174);
  object->u32_a8 = 0;
  object->u32_ac = 0;
  object->u32_b0 = 0;
  result = fn_str_pdi_ablock_2dd3_00331840(0x10, 0);
  object->u32_a8 = result;
  object->u32_ac = result;
  object->u32_b0 = result;
  FUN_001d36a8(frame.slot_5c);
  GT_STORE_P(frame.slot_5c[0] , gen_tbl_004c9e00);
  frame.slot_3c = 0;
  frame.slot_38 = 0;
  frame.slot_34 = 0;
  frame.slot_30 = 0;
  FUN_003e2674(result, 0, frame.slot_5c, frame.slot_60);
  GT_STORE_P(frame.slot_5c[0] , gen_tbl_004c9e00);
  FUN_001d2684(frame.slot_5c);
  object->u32_ac = object->u32_a8;
  object->u32_b4 = 0;
  return;
}
