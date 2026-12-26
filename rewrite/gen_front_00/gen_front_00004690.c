/* GT PSP EBOOT 0x00004690 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *gen_front_00004690(void *value, u32 *object2)
{
  GenFrame_00004690 frame;
  s32 *handle;
  s32 result;
  s32 result2;
  s32 word;
  GenObj_front_00004690_ptr2 *entry;
  GenObj_front_00004690_ptr3 *entry2;
  s32 *handle2;
  gen_callee_0030c204(frame.f_50, *object2, 1);
  handle = frame.f_98;
  handle2 = frame.f_50;
  do
  {
    entry2 = (void *) handle2;
    entry = (void *) handle;
    result = entry2->f_4;
    result2 = entry2->f_8;
    word = entry2->f_c;
    entry->f_0 = entry2->f_0;
    handle2 = ((void *) entry2) + 0x10;
    entry->f_4 = result;
    entry->f_8 = result2;
    entry->f_c = word;
    handle = &entry->f_10;
  }
  while (handle2 != (frame.f_50 + 0xc));
  result = *handle2;
  result2 = entry2->f_14;
  entry->f_18 = entry2->f_18;
  entry->f_10 = result;
  entry->f_14 = result2;
  if (frame.f_98[0] == 0)
  {
    gen_callee_0022ea94(frame.f_a0);
    result = frame.f_a0[0];
    result2 = frame.f_98[8];
    if (frame.f_a0[0] == 0)
    {
      gen_callee_00257b7c(gen_arru8_00494024);
      result2 = frame.f_98[8];
    }
    gen_callee_0022e350(gt_ptr_from_u32(result), result2, frame.f_98[4], 1);
    gen_callee_00331254(result2);
    if (frame.f_a0[0] == 0)
    {
      gen_callee_00257b7c(gen_arru8_00494024);
    }
    gen_callee_0023cc24(value, frame.f_a0[0] + 0x14);
    gen_callee_002579ec(frame.f_a0);
  }
  else
  {
    gen_callee_0023cc14(value, gen_arrs32_004f2ed8);
  }
  return value;
}
