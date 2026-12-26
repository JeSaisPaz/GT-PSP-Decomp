/* GT PSP EBOOT 0x00234b2c - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 gen_save_23_00234b2c(GenObj_save_23_arg0_77443c *value)
{
  s32 state;
  state = (s32) value->f_40;
  if (state < 0x259)
  {
    if (state < 0x3d)
    {
      if (0x1e < state)
      {
        state = (state / 5) * 5;
      }
    }
    else
    {
      state = (state / 10) * 10;
    }
  }
  else
  {
    state = (state / 0x3c) * 0x3c;
  }
  return state;
}
