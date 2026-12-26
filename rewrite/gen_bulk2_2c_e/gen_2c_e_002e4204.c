/* GT PSP EBOOT 0x002e4204 - leaf helper */
#include "gen_bulk2_2c_e.h"

void gen_2c_e_002e4204(GenObj_2c_e_arg0_299d3d *value, GenObj_2c_e_arg1_a0a6e3 *value2)
{
  s16 state;
  GenObj_2c_e_002e4204_tmp *entry;
  u32 result;
  s8 state2;
  s16 *cursor;
  u32 result2;
  s32 offset;
  s32 state3;
  s32 result3;
  result2 = value2->f_8;
  state3 = value2->f_4;
  result3 = (s32) GT_LOAD_P(GenObj_2c_e_GenObjNest_002e4204_1, value->f_10)->f_12;
  entry = gen_callee_002d81cc(result3);
  if (entry != 0)
  {
    result = gen_callee_002d8094((s32) GT_LOAD_P(GenObj_2c_e_GenObjNest_002e4204_1, value->f_10)->f_12, result2);
    entry = 0;
    if ((-1) < GT_LOAD_P(GenObj_2c_e_002e4204_tmp, value->f_1c)->f_8)
    {
      entry = GT_LOAD_P(GenObj_2c_e_002e4204_tmp, value->f_1c);
    }
    while (entry != 0)
    {
      if (entry->f_8 == state3)
      {
        state2 = entry->f_36;
        offset = 0;
        if (state2 < '\x01')
          goto label_1;
        cursor = (void *) (((void *) entry) + 0x38);
        state = *cursor;
        while (1)
        {
          offset = offset + 1;
          cursor = cursor + 1;
          if ((-1) < state)
          {
            gen_callee_002eb874((s32) state, 7, result >> 0x10, result & 0xffff);
            state2 = entry->f_36;
          }
          if (state2 <= offset)
            break;
          state = *cursor;
        }

        entry = GT_LOAD_P(GenObj_2c_e_002e4204_tmp, entry->f_4);
      }
      else
      {
        label_1:
        entry = GT_LOAD_P(GenObj_2c_e_002e4204_tmp, entry->f_4);

      }
      if (entry->f_8 < 0)
      {
        entry = 0;
      }
    }

    gen_callee_002d8230(result3);
  }
  return;
}
