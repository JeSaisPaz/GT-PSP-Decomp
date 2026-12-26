/* GT PSP EBOOT 0x0008d3b8 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0008d3b8(GenObj_front_08_arg0_dc6c48 *value)
{
  s32 state;
  s32 offset;
  offset = 0;
  state = value->f_44;
  while (1)
  {
    offset = offset + 1;
    if (state != 0)
    {
      gen_callee_1538c9_0008b3e0(state);
      gen_callee_943b78_00360654(state);
    }
    if (offset == 3)
      break;
    state = value->f_48;
    value = ((void *) value) + 4;
  }

  return;
}
