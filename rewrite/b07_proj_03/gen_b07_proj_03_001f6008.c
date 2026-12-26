/* GT PSP EBOOT 0x001f6008 - leaf helper */
#include "b07_proj_03.h"
void gen_b07_proj_03_001f6008(Arg0Object_570bc0 *object)
{
  Frame_001f6008 frame;
  s32 offset;
  object->s32_0 = 0;
  object->s32_4 = 0;
  object->s32_8 = 0;
  offset = fn_str_pdi_ablock_2dd3_00331840(0x10, 0x20);
  object->s32_0 = offset;
  object->s32_4 = offset;
  object->s32_8 = offset + 0x20;
  frame.slot_20 = 0xffffffff;
  frame.slot_30 = 0x3f800000;
  frame.slot_24 = 0x3f800000;
  frame.slot_28 = 0x3f800000;
  frame.slot_2c = 0x3f800000;
  FUN_9886_003e2028(offset, 1, &frame.slot_30, frame.slot_40);
  object->s32_c = -1;
  object->s32_4 = object->s32_0 + 0x20;
  return;
}
