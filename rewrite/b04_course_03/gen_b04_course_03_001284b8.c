/* GT PSP EBOOT 0x001284b8 - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_001284b8(void *value, u32 value2, s32 value3, u32 value4)
{
  Frame_001284b8 frame;
  u32 result;
  void *aux_ptr;
  s32 offset;
  s64 state;
  s64 status;
  u64 code;
  GT_STORE_P(frame.slot_40 , value);
  state = FUN_0012b95c(value2, 0x19, value4);
  if (state != (-1))
  {
    result = FUN_001323fc();
    FUN_00132584(result, (u64) state, ((u8 *) &frame) + 72);
    frame.slot_15c = frame.slot_13c;
    frame.slot_160 = frame.slot_140;
    aux_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_b04_course_03_NestedView_001284b8_1, frame.slot_40)->voidptr_4) + (value3 * 0x240);
    offset = 0;
    frame.slot_154 = frame.slot_134;
    frame.slot_158 = frame.slot_138;
    frame.slot_14c = frame.slot_12c;
    frame.slot_150 = frame.slot_130;
    frame.slot_174 = frame.slot_124;
    frame.slot_178 = frame.slot_128;
    frame.slot_170 = frame.slot_120;
    frame.slot_16c = frame.slot_11c;
    frame.slot_168 = frame.slot_118;
    frame.slot_164 = frame.slot_114;
    do
    {
      __builtin_memcpy(&code, ((u8 *) &frame) + 48 + offset, 8);
      result = FUN_001323fc();
      FUN_00132584(result, code, frame.slot_c8);
      __builtin_memcpy(&code, ((u8 *) &frame) + 24 + offset, 8);
      result = FUN_001323fc();
      FUN_00132584(result, code, &frame);
      offset = offset + 8;
      FUN_001280c8(aux_ptr, frame.slot_c8, frame.slot_190);
      aux_ptr = ((u8 *) aux_ptr) + 0xc0;
    }
    while (offset != 0x18);
  }
  status = FUN_0012b95c(value2, 0x1a, value4);
  if (status != (-1))
  {
    result = FUN_001323fc();
    FUN_00132584(result, (u64) status, ((u8 *) &frame) + 136);
    frame.slot_174 = frame.slot_fc;
    frame.slot_178 = frame.slot_100;
    aux_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_b04_course_03_NestedView_001284b8_1, frame.slot_40)->voidptr_8) + (value3 * 0x240);
    offset = 0;
    frame.slot_16c = frame.slot_f4;
    frame.slot_170 = frame.slot_f8;
    frame.slot_164 = frame.slot_ec;
    frame.slot_168 = frame.slot_f0;
    frame.slot_15c = frame.slot_e4;
    frame.slot_160 = frame.slot_e8;
    frame.slot_158 = frame.slot_e0;
    frame.slot_154 = frame.slot_dc;
    frame.slot_150 = frame.slot_d8;
    frame.slot_14c = frame.slot_d4;
    do
    {
      __builtin_memcpy(&code, ((u8 *) &frame) + 24 + offset, 8);
      result = FUN_001323fc();
      FUN_00132584(result, code, frame.slot_c8);
      __builtin_memcpy(&code, ((u8 *) &frame) + 48 + offset, 8);
      result = FUN_001323fc();
      FUN_00132584(result, code, &frame);
      offset = offset + 8;
      FUN_001280c8(aux_ptr, frame.slot_c8, frame.slot_190);
      aux_ptr = ((u8 *) aux_ptr) + 0xc0;
    }
    while (offset != 0x18);
  }
  return;
}
