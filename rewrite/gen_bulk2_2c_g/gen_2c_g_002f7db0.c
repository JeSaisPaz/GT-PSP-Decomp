/* GT PSP EBOOT 0x002f7db0 - leaf helper */
#include "gen_bulk2_2c_g.h"

void gen_2c_g_002f7db0(GenObj_2c_g_arg0_e2bc65 *value, s32 value2, void *value3)
{
  GenObj_2c_g_002f7db0_tmp *entry;
  u32 result;
  GenObj_2c_g_002f7db0_ptr *entry2;
  u32 state;
  s32 offset;
  s32 offset2;
  state = (u32) value->f_16;
  if (state != 0)
  {
    offset2 = 0;
    offset = 0;
    do
    {
      entry2 = (void *) (GT_LOAD_P(u8, value->f_1c) + offset);
      if ((value3 == 0) || ((entry = gen_callee2_00331fd8(GT_LOAD_P(GenObj_2c_g_002f7db0_tmp, entry2->f_0), value3), entry == 0)))
      {
        result = gen_callee_002f88c8(value, (s32) entry2->f_a);
        entry = gen_callee_002f88b8(result, 0x47);
        if (entry != 0)
        {
          entry->f_d = (s8) value2;
        }
        if (value2 == 0)
        {
          entry = gen_callee_002f88c0(result, 0x69);
          if (entry != 0)
          {
            entry->f_e = 0x55;
          }
          entry = gen_callee_002f88c0(result, 0x6a);
          if (entry == 0)
            goto label_1;
          entry->f_e = 0x56;
          state = (u32) value->f_16;
        }
        else
        {
          entry = gen_callee_002f88c0(result, 0x55);
          if (entry != 0)
          {
            entry->f_e = 0x69;
          }
          entry = gen_callee_002f88c0(result, 0x56);
          if (entry == 0)
          {
            label_1:
            state = (u32) value->f_16;

          }
          else
          {
            entry->f_e = 0x6a;
            state = (u32) value->f_16;
          }
        }
      }
      offset2 = offset2 + 1;
      offset = offset + 0xc;
    }
    while (offset2 < ((s32) state));
  }
  return;
}
