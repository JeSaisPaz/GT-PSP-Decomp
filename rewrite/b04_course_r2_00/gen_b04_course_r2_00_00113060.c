/* GT PSP EBOOT 0x00113060 - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_00113060(s32 value, Arg1Object_0185f6 *value2, u32 value3, u32 value4)
{
  Frame_00113060 frame;
  (void) value3;
  FUN_00106ef0(value + 4, value2->u32_1c);
  GT_STORE_P(frame.slot_20 , gen_tbl_004c18a8);
  frame.slot_1c = value4;
  FUN_0010700c(value + 4, value2->u32_4, value2->u32_8, &frame.slot_20, value2->u8_28);
  GT_STORE_P(frame.slot_20 , gen_tbl_004d3310);
  FUN_002f084c(&frame.slot_20);
  return;
}
