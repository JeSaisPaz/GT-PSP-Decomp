/* GT PSP EBOOT 0x000c3c40 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000c3c40_op(s32 value, s32 value2)
{
  u8 word;
  s32 offset;
  s32 offset2;
  s32 offset3;
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      gen_data_004df0e4 = 0xffffffff;
      gen_data_004df0ec = 0;
      gen_data_004df0d8 = 0;
      gen_u8_004df0dc = 0;
      gen_data_004df0e0 = 0xffffffff;
      gen_data_004df0e8 = 0;
      gen_data_004df0d4 = 0;
      gen_callee_43eac0_00324dcc(gen_arru8_004df0f0);
      offset3 = 3;
      offset2 = 2;
      do
      {
        do
        {
          for (offset = 3; offset != 0; offset = offset + (-1))
          {
          }

          offset2 = offset2 + (-1);
        }
        while (offset2 != 0);
        offset3 = offset3 + (-1);
        offset2 = 2;
      }
      while (offset3 != (-1));
      offset2 = 0x8a;
      do
      {
        word = offset2 != (-1);
        offset2 = offset2 + (-1);
      }
      while (word);
      offset2 = 0x27;
      do
      {
        word = offset2 != 0;
        offset2 = offset2 + (-1);
      }
      while (word);
      gen_data_004dfb9c = 1;
      gen_data_004dfba0 = 0;
      gen_data_004dfb98 = 1;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    gen_callee_ad8094_00324dc4(gen_arru8_004df0f0);
    return;
  }
  return;
}
