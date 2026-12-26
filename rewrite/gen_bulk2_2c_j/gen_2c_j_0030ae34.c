/* GT PSP EBOOT 0x0030ae34 - leaf helper */
#include "gen_bulk2_2c_j.h"

u32 *gen_2c_j_0030ae34(u32 *object, u32 value2, GenObj_2c_j_arg2_cd63f9 *object3)
{
  GenFrame_0030ae34 frame;
  u32 *handle;
  GenObj_2c_j_0030ae34_tmp *entry;
  u32 word;
  u32 word2;
  u32 word3;
  GenObj_2c_j_0030ae34_ptr2 *entry2;
  u32 *handle2;
  GenObj_2c_j_0030ae34_ptr4 *entry3;
  gen_callee3_00308e58(object);
  gen_callee_00309c34(frame.f_140);
  entry = gen_callee_0030aa48(frame.f_140, value2);
  if (entry != 0)
  {
    frame.f_1c = object3->f_4;
    frame.f_20 = object3->f_0;
    frame.f_18 = 0;
    entry->f_7c = 1;
    entry->f_94 = 9;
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
  gen_callee_00309ca8(frame.f_140);
  return object;
}
