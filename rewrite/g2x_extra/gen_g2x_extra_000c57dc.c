/* GT PSP EBOOT 0x000c57dc - leaf helper */
#include "g2x_extra.h"
void gen_g2x_extra_000c57dc(s32 value, s32 value2)
{
  u8 word;
  s32 offset;
  s32 delta;
  s32 distance;
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      gen_data_004dfbf4 = 0xffffffff;
      gen_data_004dfbd4 = 0xffffffff;
      gen_data_004dfbec = 0xffffffff;
      gen_data_004dfbf0 = 0xffffffff;
      gen_data_004dfc00 = 0xffffffff;
      gen_data_004dfc04 = 0xffffffff;
      gen_u8_004dfbd8 = 0;
      gen_data_004dfbdc = 0;
      gen_data_004dfbe0 = 0;
      gen_data_004dfbe4 = 0;
      gen_data_004dfbe8 = 0;
      gen_data_004dfbf8 = 0;
      gen_data_004dfbd0 = 0xffffffff;
      thunk_FUN_003304b0(gen_arru8_004dfc08);
      distance = 10;
      do
      {
        delta = 2;
        do
        {
          offset = 3;
          do
          {
            word = offset != 0;
            offset = offset + (-1);
          }
          while (word);
          delta = delta + (-1);
        }
        while (delta != 0);
        delta = 1;
        do
        {
          for (offset = 2; offset != (-1); offset = offset + (-1))
          {
          }

          delta = delta + (-1);
        }
        while (delta != (-1));
        distance = distance + (-1);
      }
      while (distance != 0);
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    sceKernelDeleteLwMutex_00324dc4(gen_arru8_004dfc08);
    return;
  }
  return;
}
