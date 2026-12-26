/* GT PSP EBOOT 0x002f8230 - leaf helper */
#include "gen_bulk2_2c_g.h"

u32 gen_2c_g_002f8230(s32 value, u32 value2, s32 value3, s32 value4)
{
  s32 state;
  s32 offset;
  s32 offset2;
  s32 offset3;
  if (0 < value)
  {
    offset2 = 0;
    do
    {
      if (((offset2 != value4) && ((offset3 = offset2 + 1, offset2 != value3))) && (offset3 < value))
      {
        do
        {
          if (((offset3 != value4) && ((offset = offset3 + 1, offset3 != value3))) && (offset < value))
          {
            do
            {
              if (((offset != value4) && (offset != value3)) && ((state = gen_callee_002f7fec(value2, value3, offset2, offset3, offset, value4), state != 0)))
              {
                return 1;
              }
              offset = offset + 1;
            }
            while (offset != value);
          }
          offset3 = offset3 + 1;
        }
        while (offset3 < value);
      }
      offset2 = offset2 + 1;
    }
    while (offset2 < value);
  }
  return 0;
}
