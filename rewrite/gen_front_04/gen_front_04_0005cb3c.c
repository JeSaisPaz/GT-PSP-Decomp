/* GT PSP EBOOT 0x0005cb3c - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_04_0005cb3c(s32 value, s32 value2, GenObj_front_04_arg2_418e83 *object3)
{
  GenFrame_0005cb3c frame;
  u8 word;
  u8 *handle;
  GenObj_front_04_0005cb3c_tmp *entry;
  GenObj_front_04_0005cb3c_tmp2 *entry2;
  entry2 = GT_LOAD_P(GenObj_front_04_0005cb3c_tmp2, object3->f_0);
  entry = ((void *) (((void *) entry2) + (value * 0x50))) + 0x4120;
  gen_callee_282950_000a39ac(frame.f_c0, 0);
  handle = frame.f_80;
  while (1)
  {
    gen_callee_03ee26_00093b8c(handle);
    if ((((void *) handle) + 0x30) == (((void *) frame.f_50) + 0x30))
      break;
    handle = ((void *) handle) + 0x30;
  }

  gen_callee_d16528_00062510(entry->f_44, entry->f_48, frame.f_b8, frame.f_c0, frame.f_80);
  gen_callee_65f43f_00094570(entry2->f_5b4, value, value2, ((void *) frame.f_80) + (value2 * 0x30));
  handle = frame.f_50;
  do
  {
    gen_callee_dce70a_000938b4(handle);
    word = frame.f_80 != handle;
    handle = ((void *) handle) + (-0x30);
  }
  while (word);
  gen_callee_7ab1f8_000a3548(frame.f_c0);
  return;
}
