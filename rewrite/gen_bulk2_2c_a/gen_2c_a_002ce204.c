/* GT PSP EBOOT 0x002ce204 - leaf helper */
#include "gen_bulk2_2c_a.h"

void gen_2c_a_002ce204(GenObj_2c_a_arg0_32f162 *value)
{
  s16 *handle;
  GenObj_2c_a_002ce204_tmp *entry;
  GenObj_2c_a_002ce204_tmp2 *entry2;
  void *cursor;
  float fvalue;
  cursor = ((void *) value) + 0x2a4;
  if ((-1) < value->f_2aa)
  {
    entry = cursor + (value->f_2aa * 0x7c);
    entry2 = ((void *) entry) + 0xc;
    if (entry2 != 0)
    {
      fvalue = entry->f_58;
      while (1)
      {
        if (fvalue != 0.0f)
        {
          entry2->f_5b_u8 = 1;
        }
        if (((u8) entry2->f_5b) == '\0')
        {
          entry = GT_LOAD_P(GenObj_2c_a_002ce204_tmp, entry2->f_1c);
          if (entry != 0)
          {
            entry->f_1e = 0;
            entry->f_1f = 0;
          }
          entry2 = gen_callee_00439d14(cursor, entry2);
          if (entry2 == 0)
          {
            return;
          }
        }
        else
        {
          entry2->f_5b = ((u8) entry2->f_5b) + (-1);
        }
        handle = (void *) (((void *) entry2) + 0xe);
        entry = cursor + ((*handle) * 0x7c);
        entry2 = ((void *) entry) + 0xc;
        if ((*handle) < 0)
        {
          return;
        }
        if (entry2 == 0)
          break;
        fvalue = entry->f_58;
      }

      return;
    }
  }
  return;
}
