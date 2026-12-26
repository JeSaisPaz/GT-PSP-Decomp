/* GT PSP EBOOT 0x000719bc - leaf helper */
#include "gen_sg2_c3.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void gen_sg2_c3_000719bc(GenObj_sg2_c3_arg0_1a8390 *value)
{
  s8 state;
  s8 *handle;
  s8 *cursor;
  cursor = GT_LOAD_P(void, value->f_8);
  if (cursor != 0)
  {
    cursor[value->f_4] = '\0';
    handle = cursor + value->f_4;
    if (cursor != handle)
    {
      state = *cursor;
      while (1)
      {
        if (state == '\n')
        {
          *cursor = '\0';
        }
        else
          if (state == '\r')
        {
          *cursor = '\0';
        }
        cursor = cursor + 1;
        if (cursor == handle)
          break;
        state = *cursor;
      }

    }
  }
  return;
}
