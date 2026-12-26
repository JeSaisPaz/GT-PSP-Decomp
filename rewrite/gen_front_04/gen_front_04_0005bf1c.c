/* GT PSP EBOOT 0x0005bf1c - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_04_0005bf1c(GenObj_front_04_arg0_c958e6 *object, s32 value2, void *value3)
{
  GenFrame_0005bf1c frame;
  u8 word;
  GenObj_front_04_0005bf1c_tmp *entry;
  u8 *handle;
  entry = gen_callee_9010a6_000d8d28(GT_LOAD_P(GenObj_front_04_0005bf1c_tmp, object->f_0)->f_5ac, value2);
  if (entry != 0)
  {
    if (value3 != 0)
    {
      gen_callee_6fa024_000a2c18(value3, ((void *) entry) + 8);
    }
    gen_callee_ffa043_000d2ecc(gt_ptr_from_u32(GT_LOAD_P(GenObj_front_04_0005bf1c_tmp, object->f_0)->f_5ac), value2);
    entry = ((void *) (((void *) GT_LOAD_P(GenObj_front_04_0005bf1c_tmp, object->f_0)) + (value2 * 0x50))) + 0x4120;
    entry->f_24 = 0;
    gen_callee_282950_000a39ac(frame.f_c0, 0);
    handle = frame.f_80;
    while (1)
    {
      gen_callee_03ee26_00093b8c(handle);
      if ((((void *) frame.f_50) + 0x30) == (((void *) handle) + 0x30))
        break;
      handle = ((void *) handle) + 0x30;
    }

    gen_callee_d16528_00062510(entry->f_44, entry->f_48, frame.f_b8, frame.f_c0, frame.f_80);
    frame.f_b4 = 1;
    frame.f_ae = 0;
    frame.f_ad = 0;
    gen_callee_dc7019_000621b8(entry->f_44, entry->f_48, frame.f_b8, frame.f_c0, 0, frame.f_80);
    handle = frame.f_50;
    do
    {
      gen_callee_dce70a_000938b4(handle);
      word = frame.f_80 != handle;
      handle = ((void *) handle) + (-0x30);
    }
    while (word);
    gen_callee_7ab1f8_000a3548(frame.f_c0);
  }
  return;
}
