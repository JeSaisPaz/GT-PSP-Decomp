/* GT PSP EBOOT 0x0036041c - leaf helper */
#include "gen_bulk2_33_g.h"

u32 gen_33_g_0036041c(s8 *object)
{
  s32 state;
  u32 word;
  word = 0;
  if ((*object) == '\0')
  {
    gen_callee_00360260();
    state = gen_callee_003603a8(object);
    word = 1;
    if (state == 0)
    {
      gen_callee_00360344();
      return 0;
    }
  }
  return word;
}
