/* GT PSP EBOOT 0x00371b04 - leaf helper */
#include "gen_bulk2_33_i.h"

u64 gen_33_i_00371b04(GenObj_33_i_arg0_d03d33 *value, u32 value2, u32 value3, u32 value4)
{
  GenFrame_00371b04 frame;
  u32 *handle;
  void *handle2;
  u32 word;
  u32 word2;
  u32 word3;
  GenObj_33_i_00371b04_ptr2 *entry;
  u32 *handle3;
  GenObj_33_i_00371b04_ptr4 *entry2;
  u8 word4;
  GT_STORE_P(frame.f_80 , value);
  GT_STORE_P(frame.f_70 , value);
  frame.f_6c = value2;
  frame.f_68 = value3;
  frame.f_64 = value4;
  if (value->f_c == 0)
  {
    return gen_callee_003718a4(value, value2, gt_u32_from_ptr(__builtin_return_address(0)), value4);
  }
  else
  {
    gen_callee_0037070c(frame.f_a50, &word4, value3);
    handle3 = frame.f_a50;
    handle = ((void *) frame.f_a50) + 0x13a;
    do
    {
      entry2 = (void *) handle;
      entry = (void *) handle3;
      word = entry->f_4;
      word2 = entry->f_8;
      word3 = entry->f_c;
      entry2->f_0 = entry->f_0;
      handle3 = ((void *) entry) + 0x10;
      entry2->f_4 = word;
      entry2->f_8 = word2;
      entry2->f_c = word3;
      handle2 = GT_LOAD_P(GenObj_33_i_arg0_d03d33, frame.f_80);
      handle = &entry2->f_10;
    }
    while (handle3 != (((void *) frame.f_a50) + 0x138));
    word = entry->f_14;
    entry2->f_10 = *handle3;
    entry2->f_14 = word;
    handle2 = gen_callee2_003713bc(handle2, ((void *) frame.f_a50) + 0x13a);
    if (handle2 != ((void *) 7))
    {
      gen_callee_00373b04();
    }
    return gen_callee_0036fd9c(frame.f_a50, ((void *) frame.f_a50) + 0x13a);
  }
}
