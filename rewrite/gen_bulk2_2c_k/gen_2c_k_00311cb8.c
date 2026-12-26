/* GT PSP EBOOT 0x00311cb8 - leaf helper */
#include "gen_bulk2_2c_k.h"

u32 *gen_2c_k_00311cb8(u32 *object, u32 value2, GenObj_2c_k_arg2_cd63f9 *object3)
{
  GenFrame_00311cb8 frame;
  u32 *handle;
  GenObj_2c_k_00311cb8_tmp *entry;
  u32 word;
  u32 word2;
  u32 word3;
  GenObj_2c_k_00311cb8_ptr2 *entry2;
  u32 *handle2;
  GenObj_2c_k_00311cb8_ptr4 *entry3;
  gen_callee_00308e58(object);
  gen_callee_00311c84(frame.f_150);
  entry = gen_callee_0030aa48(frame.f_150, value2);
  if (entry != 0)
  {
    frame.f_2c = object3->f_4;
    frame.f_30 = object3->f_0;
    frame.f_44 = 1;
    frame.f_28 = 0;
    entry->f_7c = 0;
    gen_callee_00309e3c(entry);
    handle2 = (void *) (((void *) entry) + 0xa8);
    handle = object;
    do
    {
      entry3 = (void *) handle;
      entry2 = (void *) handle2;
      word = entry2->f_4;
      word2 = entry2->f_8;
      word3 = entry2->f_c;
      entry3->f_0 = entry2->f_0;
      handle2 = ((void *) entry2) + 0x10;
      entry3->f_4 = word;
      entry3->f_8 = word2;
      entry3->f_c = word3;
      handle = &entry3->f_10;
    }
    while (handle2 != ((void *) (((void *) entry) + 0xd8)));
    word = *handle2;
    word2 = entry2->f_14;
    entry3->f_18 = entry2->f_18;
    entry3->f_10 = word;
    entry3->f_14 = word2;
    gen_callee_0030aa58(entry);
  }
  gen_callee_003119f4(frame.f_150);
  return object;
}
