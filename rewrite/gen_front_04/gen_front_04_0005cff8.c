/* GT PSP EBOOT 0x0005cff8 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_04_0005cff8(GenObj_front_04_arg0_10f6f4 *object, s32 value2, s32 value3, void *value4)
{
  GenFrame_0005cff8 frame;
  u8 word;
  s32 state;
  u8 *handle;
  u8 *handle2;
  GenObj_front_04_0005cff8_tmp2 *entry;
  entry = ((void *) (((void *) GT_LOAD_P(GenObj_front_04_0005cff8_tmp2, object->f_0)) + (value2 * 0x50))) + 0x4120;
  gen_callee_282950_000a39ac(frame.f_c0, 0);
  handle2 = frame.f_80;
  do
  {
    handle = ((void *) handle2) + 0x30;
    gen_callee_03ee26_00093b8c(handle2);
    handle2 = handle;
  }
  while ((((void *) frame.f_50) + 0x30) != handle);
  gen_callee_d16528_00062510(entry->f_44, entry->f_48, frame.f_b8, frame.f_c0, frame.f_80);
  state = (s32) frame.f_ae;
  if (state <= value3)
  {
    frame.f_ae = frame.f_ae + '\x01';
    value3 = state;
  }
  gen_callee_954852_00093470(((void *) frame.f_80) + (value3 * 0x30), value4);
  if (entry->f_18 == '\0')
  {
    gen_callee_e7e9df_00059868(GT_LOAD_P(GenObj_front_04_GenObjNest_0005cff8_2, GT_LOAD_P(GenObj_front_04_0005cff8_tmp2, object->f_0)->f_3f50)->f_0 + (entry->f_1e * 0x188), value3, value4);
  }
  frame.f_af = 1;
  gen_callee_dc7019_000621b8(entry->f_44, entry->f_48, frame.f_b8, frame.f_c0, (s32) frame.f_ae, frame.f_80);
  handle2 = frame.f_50;
  do
  {
    gen_callee_dce70a_000938b4(handle2);
    word = frame.f_80 != handle2;
    handle2 = ((void *) handle2) + (-0x30);
  }
  while (word);
  gen_callee_7ab1f8_000a3548(frame.f_c0);
  return;
}
