/* GT PSP EBOOT 0x0021811c - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_21_0021811c(void)
{
  s32 state;
  u32 word;
  state = gen_callee_ded33f_003292b4();
  word = 2;
  if ((state != 0) && ((word = 0xffffffff, state == 1)))
  {
    state = gen_callee_77db12_003292c0();
    word = 0;
    if ((state != 1) && ((word = 1, (state != 5) && (state != 0))))
    {
      word = 0xfffffffe;
    }
  }
  return word;
}
