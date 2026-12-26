/* GT PSP EBOOT 0x00354874 - leaf helper */
#include "p2r9g_b13_00.h"
u8 *p2r9g_p2r9g_b13_00_00354874(u32 value)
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
          return (u8 *) ((__INTPTR_TYPE__) (u32) (state < 7));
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
      gen_u8_00568f48 = 1;
      gen_data_00568e6c = gen_data_00568e6c | 8;
      return gen_arru8_00568e00;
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
        gen_u8_00569040 = 1;
        gen_data_00568e6c = gen_data_00568e6c | 0x200;
        return gen_arru8_00568e00;
      }
      state = 10;
      if (value != 0x8002)
      {
        return (u8 *) ((__INTPTR_TYPE__) 0x8002);
      }
    }
  }
  return FUN_00354814(gen_arru8_00568e00, 1u << (state & 0x1f));
}
