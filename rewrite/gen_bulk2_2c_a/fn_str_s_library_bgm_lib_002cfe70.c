/* GT PSP EBOOT 0x002cfe70 - leaf helper */
#include "gen_bulk2_2c_a.h"

void fn_str_s_library_bgm_lib_002cfe70(void)
{
  GenFrame_002cfe70 frame;
  u32 *handle;
  u32 result;
  u32 word;
  u32 word2;
  GenObj_2c_a_002cfe70_ptr2 *entry;
  GenObj_2c_a_002cfe70_ptr3 *entry2;
  u32 *handle2;
  gen_data_0053c4d0 = gen_data_0053c4d0 + 1;
  if (gen_data_0053c4d0 == 1)
  {
    result = gen_callee_002cf54c();
    gen_callee_00333640(frame.f_450, gen_str_004b0a3c, result);
    gen_callee_0030c204(frame.f_50, frame.f_450, 1);
    handle = frame.f_490;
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
    entry->f_14 = word;
    entry->f_10 = result;
    gen_data_0053c4cc = frame.f_490[8];
    gen_callee_002cfd7c(frame.f_490[8]);
  }
  return;
}
