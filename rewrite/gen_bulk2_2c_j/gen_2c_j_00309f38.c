/* GT PSP EBOOT 0x00309f38 - leaf helper */
#include "gen_bulk2_2c_j.h"

void gen_2c_j_00309f38(GenObj_2c_j_arg0_523373 *value)
{
  GenFrame_00309f38 frame;
  u32 *handle;
  u32 word;
  u32 word2;
  u32 word3;
  GenObj_2c_j_00309f38_ptr2 *entry;
  GenObj_2c_j_00309f38_ptr3 *entry2;
  u32 *handle2;
  value->f_7c = 4;
  value->f_94 = 5;
  value->f_30 = 0;
  value->f_34 = 0;
  value->f_38 = 0;
  value->f_50 = 0;
  value->f_54 = 0;
  value->f_58 = 0;
  value->f_68 = 0;
  value->f_78 = 0;
  value->f_74 = 0;
  value->f_70 = 0;
  value->f_6c = 0;
  value->f_90 = 0;
  value->f_a4 = 0;
  gen_callee_00308e58(frame.f_50);
  handle = (void *) (((void *) value) + 0xa8);
  handle2 = frame.f_50;
  do
  {
    entry2 = (void *) handle2;
    entry = (void *) handle;
    word = entry2->f_4;
    word2 = entry2->f_8;
    word3 = entry2->f_c;
    entry->f_0 = entry2->f_0;
    handle2 = ((void *) entry2) + 0x10;
    entry->f_4 = word;
    entry->f_8 = word2;
    entry->f_c = word3;
    handle = &entry->f_10;
  }
  while (handle2 != (frame.f_50 + 0xc));
  word = *handle2;
  word2 = entry2->f_14;
  entry->f_18 = entry2->f_18;
  entry->f_10 = word;
  entry->f_14 = word2;
  value->f_f4 = 0;
  value->f_e8 = 0;
  value->f_e9 = 0;
  value->f_ec = 0;
  value->f_f0 = 0;
  return;
}
