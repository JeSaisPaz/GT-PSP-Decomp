/* GT PSP EBOOT 0x002f1bf0 - leaf helper */
#include "gen_bulk2_2c_f.h"

void gen_2c_f_002f1bf0(GenObj_2c_f_arg0_975cd2 *value, s32 value2, void *value3)
{
  GenFrame_002f1bf0 frame;
  s16 state;
  GenObj_2c_f_002f1bf0_tmp *entry;
  s16 state2;
  entry = (void *) ((u8 *) GT_LOAD_P(GenObj_2c_f_002f1bf0_tmp, value->f_9c) + (value2 * 0x80));
  state = entry->f_8;
  if ((-1) < state)
  {
    gen_callee5_0034a734(frame.f_60, value3);
    gen_2c_f_002f1bf0(value, (s32) state, frame.f_60);
  }
  gen_callee2_002f1830(value3, ((void *) entry) + 0x50, ((void *) entry) + 0x40, ((void *) entry) + 0x5c, entry->f_c);
  state2 = entry->f_6;
  if ((-1) < state2)
  {
    gen_callee5_0034a734(frame.f_a0, value3);
    gen_2c_f_002f1bf0(value, (s32) state2, frame.f_a0);
  }
  if ((-1) < entry->f_a)
  {
    gen_callee2_0034cd70(value3);
    gen_callee2_00375bac(GT_LOAD_P(void, value->f_50) + (entry->f_a * 0x48), value3, 0x40);
  }
  return;
}
