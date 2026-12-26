/* GT PSP EBOOT 0x00078fc0 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00078fc0(GenObj_front_06_arg0_52e45d *value)
{
  GenFrame_00078fc0 frame;
  u32 word;
  u32 word2;
  u32 word3;
  GenObj_front_06_00078fc0_ptr *entry;
  u32 *handle;
  u32 *handle2;
  GenObj_front_06_00078fc0_ptr4 *entry2;
  handle2 = GT_LOAD_P(void, value->f_8);
  gen_callee_226e02_00078da4(frame.f_410);
  handle = frame.f_410;
  do
  {
    entry2 = (void *) handle2;
    entry = (void *) handle;
    word = entry->f_4;
    word2 = entry->f_8;
    word3 = entry->f_c;
    entry2->f_0 = entry->f_0;
    handle = ((void *) entry) + 0x10;
    entry2->f_4 = word;
    entry2->f_8 = word2;
    entry2->f_c = word3;
    handle2 = &entry2->f_10;
  }
  while (handle != (((void *) frame.f_410) + 0xfc));
  word = *handle;
  word2 = entry->f_14;
  entry2->f_18 = entry->f_18;
  entry2->f_10 = word;
  entry2->f_14 = word2;
  return;
}
