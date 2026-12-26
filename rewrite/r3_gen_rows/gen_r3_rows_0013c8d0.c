/* GT PSP EBOOT 0x0013c8d0 - leaf helper */
#include "r3_gen_rows.h"

void *gen_r3_rows_0013c8d0(GenObj_r3_rows_arg0_7f84ae *object, GenObj_r3_rows_arg1_f1d49f *value2, u32 value3_word, u32 value4_word, u32 value5_word, u32 value6, void *value7, u32 value8_word)
{
  u8 value3 = (u8) value3_word;
  u8 value4 = (u8) value4_word;
  u8 value5 = (u8) value5_word;
  u8 value8 = (u8) value8_word;
  u8 offset;
  u8 word;
  u8 word2;
  u8 word3;
  void *handle;
  void *handle2;
  s32 state;
  GenObj_r3_rows_0013c8d0_ptr *entry;
  GenObj_r3_rows_0013c8d0_tmp4 *entry2;
  GenObj_r3_rows_0013c8d0_tmp4 *entry3;
  s32 offset2;
  s32 state2;
  handle = GT_LOAD_P(void, object->f_c);
  entry = GT_LOAD_P(GenObj_r3_rows_0013c8d0_ptr, object->f_8);
  offset2 = object->f_0;
  if (value7 == 0)
  {
    handle2 = gen_callee_00141ecc(object);
    gen_callee_001542f8(handle2);
  }
  else
  {
    gen_callee_00141e80(object, value7);
  }
  entry->f_1 = 0x7f;
  gen_callee_0013c52c(object, value6);
  entry->f_0 = value5;
  entry->f_2 = value4;
  entry->f_3 = value3;
  entry->f_e = 0;
  gen_callee_00140484(object);
  gen_callee_0013c328(object, value6, value2);
  offset = value2->f_1ff;
  word = value2->f_1f5;
  entry2 = ((void *) value2) + (((u32) offset) * 0xc0);
  word2 = entry2->f_279;
  entry3 = ((void *) value2) + ((offset + 3) * 0xc0);
  word3 = entry3->f_279;
  state = gen_callee_00149050(offset2);
  if (state == 2)
  {
    value2->f_1f5 = offset;
    entry2->f_279 = entry2->f_283;
    entry3->f_279 = entry3->f_283;
  }
  handle2 = gen_callee_0013e6c4(handle, value2, (s32) ((s8) entry->f_3), 0, value8, offset2 + 0xe0, value7);
  gen_callee_0013c290(object, value6);
  state2 = gen_callee_00149050(offset2);
  if (state2 == 2)
  {
    value2->f_1f5 = word;
    entry2->f_279 = word2;
    entry3->f_279 = word3;
  }
  gen_callee_0013c218(object,gt_ptr_from_u32(value6), 1);
  return handle2;
}
