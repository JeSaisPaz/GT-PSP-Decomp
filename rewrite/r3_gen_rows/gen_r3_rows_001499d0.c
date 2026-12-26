/* GT PSP EBOOT 0x001499d0 - leaf helper */
#include "r3_gen_rows.h"

u32 gen_r3_rows_001499d0(GenObj_r3_rows_arg0_bd4cc2 *value, s32 value2, u32 value3, s32 value4, u32 value5)
{
  GenObj_r3_rows_001499d0_tmp *entry;
  u32 word;
  s32 state;
  GenObj_r3_rows_001499d0_tmp4 *entry2;
  if (value2 < value->f_8)
  {
    entry = gen_callee_00148f40(value, value2);
    word = 0;
    if (entry->f_4 != 0)
    {
      entry = gen_callee_00148ff8(value, value2);
      entry2 = GT_LOAD_P(GenObj_r3_rows_001499d0_tmp4, entry->f_8);
      state = gen_callee_001492c0(value3);
      if (state != entry2->f_3)
      {
        if (entry2->f_3 == 4)
        {
          gen_callee_00154df8(value, value2);
          entry2->f_3 = (s8) state;
        }
        else
          if (state == 4)
        {
          gen_callee_00154e98(value, value2);
          entry2->f_3_u8 = 4;
        }
        else
        {
          entry2->f_3 = (s8) state;
        }
      }
      word = 1;
      if (value4 != 0)
      {
        gen_callee_0013c5ac(entry, value4, value5);
        word = 1;
      }
    }
  }
  else
  {
    word = 0;
  }
  return word;
}
