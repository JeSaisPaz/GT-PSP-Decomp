/* GT PSP EBOOT 0x002e3e28 - leaf helper */
#include "gen_bulk2_2c_e.h"

void gen_2c_e_002e3e28(GenObj_2c_e_arg0_532d6b *value, GenObj_2c_e_arg1_20387f *object2)
{
  s32 state;
  GenObj_2c_e_002e3e28_tmp *entry;
  GenObj_2c_e_002e3e28_tmp2 *entry2;
  s32 offset;
  s32 state2;
  s32 state3;
  s32 word;
  word = 0x18;
  state2 = object2->f_8;
  if (object2->f_0 == 6)
  {
    word = 0;
  }
  entry = 0;
  if ((-1) < GT_LOAD_P(GenObj_2c_e_002e3e28_tmp, value->f_1c)->f_8)
  {
    entry = GT_LOAD_P(GenObj_2c_e_002e3e28_tmp, value->f_1c);
  }
  state3 = object2->f_4;
  do
  {
    if (entry == 0)
    {
      return;
    }
    if ((entry->f_8 >> word) == state3)
    {
      state = (s8) entry->f_36;
      offset = 0;
      if (state < '\x01')
        goto label_1;
      entry2 = ((void *) entry) + 0x30;
      do
      {
        if ((-1) < entry2->f_8)
        {
          gen_callee_002eb874((s32) entry2->f_8, 2, 0, 0);
          if (state2 == 0)
          {
            state = (s8) entry->f_36;
          }
          else
          {
            gen_callee_002eb1a8((s32) entry2->f_8);
            state = (s8) entry->f_36;
            entry2->f_8_u16 = 0xffff;
          }
        }
        offset = offset + 1;
        entry2 = ((void *) entry2) + 2;
      }
      while (offset < state);
      entry = GT_LOAD_P(GenObj_2c_e_002e3e28_tmp, entry->f_4);
    }
    else
    {
      label_1:
      entry = GT_LOAD_P(GenObj_2c_e_002e3e28_tmp, entry->f_4);

    }
    if (entry->f_8 < 0)
    {
      entry = 0;
    }
  }
  while (1);
}
