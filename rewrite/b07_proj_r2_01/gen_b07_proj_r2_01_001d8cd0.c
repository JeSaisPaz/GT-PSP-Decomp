/* GT PSP EBOOT 0x001d8cd0 - leaf helper */
#include "b07_proj_r2_01.h"
void gen_b07_proj_r2_01_001d8cd0(Arg0Object_11212e *value, u32 value2)
{
  Frame_001d8cd0 frame;
  u32 offset;
  s32 delta;
  frame.slot_20 = 0x3f800000;
  value = (Arg0Object_11212e *) (((u8 *) (((void *) value) + (((value->s32_140 << 0x16) >> 0x1f) * (-0xc)))) + 0x110);
  frame.slot_14 = 0x3f800000;
  frame.slot_18 = 0x3f800000;
  frame.slot_1c = 0x3f800000;
  delta = value->s32_10;
  offset = (delta - value->s32_c) >> 4;
  if (value2 < offset)
  {
    FUN_00402570(&value->s32_c, value->s32_c + (value2 * 0x10), delta);
  }
  else
  {
    fn_str_vector_m_fill_insert_0040329c(&value->s32_c, delta, value2 - offset, &frame.slot_20);
  }
  return;
}
