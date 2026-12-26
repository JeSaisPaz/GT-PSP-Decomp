/* GT PSP EBOOT 0x00059ff4 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_04_00059ff4(GenObj_front_04_arg0_3e461d *value, s32 value2, u32 value3, u32 value4_word)
{
  u8 value4 = (u8) value4_word;
  GenFrame_00059ff4 frame;
  u8 word;
  void *handle;
  u8 *handle2;
  GenObj_front_04_00059ff4_tmp2 *entry;
  entry = ((void *) (((void *) value) + (value2 * 0x50))) + 0x4120;
  if (entry->f_18 == '\0')
  {
    gen_callee_282950_000a39ac(frame.f_d0, 0);
    handle2 = frame.f_90;
    while (1)
    {
      gen_callee_03ee26_00093b8c(handle2);
      if ((((void *) handle2) + 0x30) == (((void *) frame.f_60) + 0x30))
        break;
      handle2 = ((void *) handle2) + 0x30;
    }

    gen_callee_d16528_00062510(entry->f_44, entry->f_48, frame.f_c8, frame.f_d0, frame.f_90);
    handle = gen_callee_3930d9_0009da3c(value->f_5b0, value2, value3, value4);
    gen_callee_cd71ef_000a2c18(frame.f_d0, handle);
    gen_callee_dc7019_000621b8(entry->f_44, entry->f_48, frame.f_c8, frame.f_d0, (s32) frame.f_be, frame.f_90);
    gen_callee_9904c4_00059d1c(GT_LOAD_P(GenObj_front_04_GenObjNest_00059ff4_1, value->f_3f50)->f_0 + (entry->f_1e * 0x188), frame.f_d0);
    handle2 = frame.f_60;
    do
    {
      gen_callee_dce70a_000938b4(handle2);
      word = frame.f_90 != handle2;
      handle2 = ((void *) handle2) + (-0x30);
    }
    while (word);
    gen_callee_7ab1f8_000a3548(frame.f_d0);
  }
  return;
}
