/* GT PSP EBOOT 0x00312da4 - leaf helper */
#include "gen_bulk2_2c_k.h"

u32 gen_2c_k_00312da4(GenObj_2c_k_arg0_10610a *object, GenObj_2c_k_arg1_0cb016 *value2, u32 value3)
{
  GenFrame_00312da4 frame;
  u32 *handle;
  u32 result;
  u32 result2;
  u32 word;
  u32 word2;
  GenObj_2c_k_00312da4_ptr2 *entry;
  GenObj_2c_k_00312da4_ptr3 *entry2;
  u32 *handle2;
  result = GT_LOAD_FN(GenVfn_00312da4_1, GT_LOAD_P(GenVt_00312da4_object, object->f_0)->f_a0)(object, value2, gt_ptr_from_u32(value3));
  result2 = gen_callee_00313a98(result);
  GT_LOAD_FN(GenVfn_00312da4_2, GT_LOAD_P(GenVt_00312da4_object, object->f_0)->f_a8)(frame.f_60, object, result2, value2->f_98, value2->f_9c, value2->f_7c == 3);
  handle = frame.f_a0;
  handle2 = frame.f_60;
  do
  {
    entry2 = (void *) handle2;
    entry = (void *) handle;
    result2 = entry2->f_4;
    word = entry2->f_8;
    word2 = entry2->f_c;
    entry->f_0 = entry2->f_0;
    handle2 = ((void *) entry2) + 0x10;
    entry->f_4 = result2;
    entry->f_8 = word;
    entry->f_c = word2;
    handle = &entry->f_10;
  }
  while (handle2 != (frame.f_60 + 0xc));
  result2 = *handle2;
  word = entry2->f_14;
  entry->f_18 = entry2->f_18;
  entry->f_10 = result2;
  entry->f_14 = word;
  handle = (void *) (((void *) value2) + 0xa8);
  handle2 = frame.f_a0;
  do
  {
    entry2 = (void *) handle2;
    entry = (void *) handle;
    result2 = entry2->f_4;
    word = entry2->f_8;
    word2 = entry2->f_c;
    entry->f_0 = entry2->f_0;
    handle2 = ((void *) entry2) + 0x10;
    entry->f_4 = result2;
    entry->f_8 = word;
    entry->f_c = word2;
    handle = &entry->f_10;
  }
  while (handle2 != (frame.f_a0 + 0xc));
  result2 = *handle2;
  word = entry2->f_14;
  entry->f_18 = entry2->f_18;
  entry->f_10 = result2;
  entry->f_14 = word;
  return gen_callee2_00313aa8(result);
}
