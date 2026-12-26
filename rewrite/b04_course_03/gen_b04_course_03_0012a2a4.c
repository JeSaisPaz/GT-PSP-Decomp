/* GT PSP EBOOT 0x0012a2a4 - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_0012a2a4(u32 value, Arg1Object_fd89c2 *value2, Arg2Object_941300 *value3)
{
  Frame_0012a2a4 frame;
  u32 result;
  void *aux_ptr;
  s32 offset;
  u64 code;
  offset = 0;
  aux_ptr = ((void *) value2) + 0x210;
  frame.slot_e8 = value3->u32_8;
  frame.slot_e4 = value3->u32_c;
  frame.slot_dc = value3->u32_14;
  frame.slot_e0 = value3->u32_10;
  frame.slot_d8 = value3->u32_18;
  frame.slot_d4 = value3->u32_1c;
  frame.slot_d0 = value3->u32_20;
  frame.slot_cc = value3->u32_24;
  frame.slot_c8 = value3->u32_28;
  frame.slot_c4 = value3->u32_2c;
  frame.slot_c0 = value3->u32_30;
  frame.slot_bc = value3->u32_34;
  do
  {
    offset = offset + 1;
    __builtin_memcpy(&code, ((u8 *) &frame) + 24 + ((offset - 1) * 8), 8);
    result = FUN_001323fc();
    FUN_00132584(result, code, frame.slot_b8);
    __builtin_memcpy(&code, ((u8 *) &frame) + 48 + ((offset - 1) * 8), 8);
    result = FUN_001323fc();
    FUN_00132584(result, code, frame.slot_fc);
    FUN_00129d3c(value, aux_ptr, frame.slot_b8, frame.slot_fc);
    aux_ptr = ((u8 *) aux_ptr) + 0xc0;
  }
  while (offset != 3);
  result = FUN_001323fc();
  FUN_00132584(result, ((u64) value3->u32_4 << 32) | value3->u32_0, &frame);
  value2->u8_1ce = 4;
  value2->u8_1ca = frame.slot_fe;
  value2->u8_1cc = frame.slot_100;
  value2->u8_1c8 = frame.slot_fd;
  return;
}
