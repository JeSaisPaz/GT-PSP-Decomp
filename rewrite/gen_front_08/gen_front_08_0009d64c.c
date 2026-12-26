/* GT PSP EBOOT 0x0009d64c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 gen_front_08_0009d64c(GenObj_front_08_arg0_b9433b *value, s32 value2)
{
  s16 state;
  s16 *handle;
  s32 offset;
  offset = 0;
  if (0 < value->f_14)
  {
    handle = GT_LOAD_P(void, value->f_10);
    state = *handle;
    while (1)
    {
      offset = offset + 1;
      handle = ((void *) handle) + 2;
      if (state != (-1))
      {
        if (value2 == 0)
        {
          return value->f_8 + (state * 0x430);
        }
        value2 = value2 + (-1);
      }
      if (offset == value->f_14)
        break;
      state = *handle;
    }

  }
  return 0;
}
