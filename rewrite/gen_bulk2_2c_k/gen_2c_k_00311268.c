/* GT PSP EBOOT 0x00311268 - leaf helper */
#include "gen_bulk2_2c_k.h"

u32 *gen_2c_k_00311268(u32 *object, u32 value2, GenObj_2c_k_arg2_fbf332 *value3)
{
  GenFrame_00311268 frame;
  u32 *handle;
  u32 result;
  u32 word;
  u32 word2;
  GenObj_2c_k_00311268_ptr2 *entry;
  GenObj_2c_k_00311268_ptr3 *entry2;
  u32 *handle2;
  u32 result2;
  (void) value2;
  result2 = value3->f_50;
  gen_callee_00308e58(object);
  result = gen_callee_00313a98(result2);
  gen_callee_0031437c(frame.f_50, result);
  handle = frame.f_90;
  handle2 = frame.f_50;
  do
  {
    entry2 = (void *) handle2;
    entry = (void *) handle;
    result = entry2->f_4;
    word = entry2->f_8;
    word2 = entry2->f_c;
    entry->f_0 = entry2->f_0;
    handle2 = ((void *) entry2) + 0x10;
    entry->f_4 = result;
    entry->f_8 = word;
    entry->f_c = word2;
    handle = &entry->f_10;
  }
  while (handle2 != (frame.f_50 + 0xc));
  result = *handle2;
  word = entry2->f_14;
  entry->f_18 = entry2->f_18;
  entry->f_10 = result;
  entry->f_14 = word;
  handle = object;
  handle2 = frame.f_90;
  do
  {
    entry2 = (void *) handle2;
    entry = (void *) handle;
    result = entry2->f_4;
    word = entry2->f_8;
    word2 = entry2->f_c;
    entry->f_0 = entry2->f_0;
    handle2 = ((void *) entry2) + 0x10;
    entry->f_4 = result;
    entry->f_8 = word;
    entry->f_c = word2;
    handle = &entry->f_10;
  }
  while (handle2 != (frame.f_90 + 0xc));
  result = *handle2;
  word = entry2->f_14;
  entry->f_18 = entry2->f_18;
  entry->f_10 = result;
  entry->f_14 = word;
  gen_callee2_00313aa8(result2);
  return object;
}
