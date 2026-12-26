/* GT PSP EBOOT 0x00080b1c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_00080b1c(void *value)
{
  s32 state;
  state = gen_callee_55f120_002ee924(value);
  if (state == 0)
  {
    state = gen_callee_f1fbfe_002ee954(value);
    if (state == 2)
    {
      return 2;
    }
    if (state == 3)
    {
      return 3;
    }
    if (state == 1)
    {
      return 1;
    }
  }
  return 0;
}
