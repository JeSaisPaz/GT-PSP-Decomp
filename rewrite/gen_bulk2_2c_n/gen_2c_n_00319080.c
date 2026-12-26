/* GT PSP EBOOT 0x00319080 - leaf helper */
#include "gen_bulk2_2c_n.h"

s32 gen_2c_n_00319080(GenObj_2c_n_arg0_e2345f *value, u32 value2, u32 value3, u32 value4)
{
  s32 offset;
  GenObj_2c_n_00319080_ptr *entry;
  u32 state;
  u32 state2;
  s32 offset2;
  s32 offset3;
  (void) value2;
  offset3 = value->f_34;
  offset = 0;
  if (offset3 < 1)
  {
    label_1:
    offset = offset + (-1);

  }
  else
  {
    offset = offset3 >> 1;
    entry = (offset * 0x10) + ((void *) GT_LOAD_P(GenObj_2c_n_00319080_ptr, value->f_2c));
    state = entry->f_0;
    state2 = entry->f_4;
    if ((state != value3) || (state2 != value4))
    {
      offset2 = 0;
      do
      {
        if (value4 < state2)
        {
          offset3 = offset;
        }
        else
          if (value4 == state2)
        {
          if (value3 < state)
          {
            offset3 = offset;
          }
          else
          {
            offset2 = offset + 1;
          }
        }
        else
        {
          offset2 = offset + 1;
        }
        offset = (offset3 + offset2) >> 1;
        entry = (offset * 0x10) + ((void *) GT_LOAD_P(GenObj_2c_n_00319080_ptr, value->f_2c));
        if (offset3 <= offset2)
        {
          offset = -offset2;
          goto label_1;
        }
        state = entry->f_0;
        state2 = entry->f_4;
      }
      while ((state != value3) || (state2 != value4));
    }
  }
  return offset;
}
