/* GT PSP EBOOT 0x00350fb8 - leaf helper */
#include "gen_bulk2_33_d.h"

u32 gen_33_d_00350fb8(u32 value)
{
  u32 state;
  if (value < 0x6e)
  {
    state = value - 100;
    if (value < 0x6c)
    {
      if (value == 2)
      {
        state = 7;
      }
      else
      {
        if (value < 2)
        {
          return (u32) (state < 7);
        }
        if ((state < 7) == 0)
        {
          return 0;
        }
      }
    }
  }
  else
  {
    if (value == 0x77)
    {
      gen_u8_00568f48 = 0;
      gen_data_00568e6c = gen_data_00568e6c | 8;
      return gen_data_00568e6c;
    }
    if (value < 0x78)
    {
      state = value - 100;
      if (6 < (value - 0x6f))
      {
        return 0;
      }
    }
    else
    {
      if (value == 0x78)
      {
        gen_u8_00569040 = 0;
        gen_data_00568e6c = gen_data_00568e6c | 0x200;
        return gen_data_00568e6c;
      }
      state = 10;
      if (value != 0x8002)
      {
        return 0x8002;
      }
    }
  }
  return gen_33_d_00350f54(gen_arru8_00568e00, 1u << (state & 0x1f));
}
