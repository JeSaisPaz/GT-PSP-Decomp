/* GT PSP EBOOT 0x0030b264 - leaf helper */
#include "gen_bulk2_2c_j.h"

u32 *gen_2c_j_0030b264(u32 *object, u32 value2, void *value3, GenObj_2c_j_arg3_cd63f9 *object4, GenObj_2c_j_arg4_570bc0 *object5, u8 value6)
{
  GenFrame_0030b264 frame;
  u32 *handle;
  GenObj_2c_j_0030b264_tmp *entry;
  s32 word;
  s32 state;
  u32 word2;
  u32 word3;
  u32 word4;
  GenObj_2c_j_0030b264_ptr2 *entry2;
  u32 *handle2;
  GenObj_2c_j_0030b264_ptr4 *entry3;
  gen_callee3_00308e58(object);
  gen_callee_00309c34(frame.f_150);
  entry = gen_callee_0030aa48(frame.f_150, value2);
  if (entry != 0)
  {
    frame.f_2c = object4->f_4;
    frame.f_30 = object4->f_0;
    frame.f_28 = 0;
    entry->f_7c = 0;
    frame.f_44 = value6;
    gen_callee_00309e84(entry, value3);
    if (object5->f_0 == 0)
    {
      state = object5->f_8;
    }
    else
    {
      state = object5->f_4;
      entry->f_6c = object5->f_0;
      entry->f_70 = state;
      state = object5->f_8;
    }
    if (state != 0)
    {
      word = object5->f_c;
      entry->f_74 = state;
      entry->f_78 = word;
    }
    gen_callee_00309e3c(entry);
    handle2 = (void *) (((void *) entry) + 0xa8);
    handle = object;
    do
    {
      entry3 = (void *) handle;
      entry2 = (void *) handle2;
      word2 = entry2->f_4;
      word3 = entry2->f_8;
      word4 = entry2->f_c;
      entry3->f_0 = entry2->f_0;
      handle2 = ((void *) entry2) + 0x10;
      entry3->f_4 = word2;
      entry3->f_8 = word3;
      entry3->f_c = word4;
      handle = &entry3->f_10;
    }
    while (handle2 != ((void *) (((void *) entry) + 0xd8)));
    word2 = *handle2;
    word3 = entry2->f_14;
    entry3->f_18 = entry2->f_18;
    entry3->f_10 = word2;
    entry3->f_14 = word3;
    gen_callee_0030aa58(entry);
  }
  gen_callee_00309ca8(frame.f_150);
  return object;
}
