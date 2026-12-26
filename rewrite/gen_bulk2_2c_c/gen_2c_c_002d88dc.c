/* GT PSP EBOOT 0x002d88dc - leaf helper */
#include "gen_bulk2_2c_c.h"

s32 gen_2c_c_002d88dc(u32 value, s32 *object2, s32 value3, u32 value4)
{
  GenObj_2c_c_002d88dc_tmp *entry;
  GenObj_2c_c_002d88dc_tmp2 *entry2;
  s32 state;
  s32 *cursor;
  s32 offset;
  s32 offset2;
  entry = gen_callee3_002d7278(value, value4);
  if (entry != 0)
  {
    entry2 = GT_LOAD_P(GenObj_2c_c_002d88dc_tmp2, entry->f_3c);
    offset2 = 0;
    if (entry2 != 0)
    {
      state = entry->f_40;
      offset = 0;
      if (0 < state)
      {
        cursor = object2;
        do
        {
          offset = offset + 1;
          if (((value3 >> (entry2->f_8 >> 0x1c)) & 1U) != 0)
          {
            offset2 = offset2 + 1;
            if (object2 != 0)
            {
              *cursor = entry->f_14 + entry2->f_c;
              state = entry->f_40;
            }
            cursor = cursor + 1;
          }
          entry2 = (void *) (&entry2->f_8);
        }
        while (offset < state);
      }
      return offset2;
    }
  }
  return 0;
}
