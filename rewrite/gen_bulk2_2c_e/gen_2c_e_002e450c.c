/* GT PSP EBOOT 0x002e450c - leaf helper */
#include "gen_bulk2_2c_e.h"

void gen_2c_e_002e450c(GenObj_2c_e_arg0_362563 *value, GenObj_2c_e_arg1_9266ff *value2)
{
  s16 state;
  u32 state2;
  s8 state3;
  GenObj_2c_e_002e450c_tmp2 *entry;
  u32 state4;
  s16 *cursor;
  s32 offset;
  s32 state5;
  state5 = value2->f_4;
  state2 = value->f_c;
  if (state5 == 0)
  {
    state4 = state2 & 0xfffffffb;
  }
  else
  {
    state4 = state2 | 4;
  }
  if (state2 != state4)
  {
    value->f_c = state4;
    entry = 0;
    if ((-1) < GT_LOAD_P(GenObj_2c_e_002e450c_tmp2, value->f_1c)->f_8)
    {
      entry = GT_LOAD_P(GenObj_2c_e_002e450c_tmp2, value->f_1c);
    }
    while (entry != 0)
    {
      state3 = entry->f_36;
      offset = 0;
      if ('\0' < state3)
      {
        cursor = (void *) (((void *) entry) + 0x38);
        state = *cursor;
        while (1)
        {
          offset = offset + 1;
          cursor = cursor + 1;
          if ((-1) < state)
          {
            gen_callee_002eb874((s32) state, 6, state5, 0);
            state3 = entry->f_36;
          }
          if (state3 <= offset)
            break;
          state = *cursor;
        }

      }
      entry = GT_LOAD_P(GenObj_2c_e_002e450c_tmp2, entry->f_4);
      if (entry->f_8 < 0)
      {
        entry = 0;
      }
    }

  }
  return;
}
