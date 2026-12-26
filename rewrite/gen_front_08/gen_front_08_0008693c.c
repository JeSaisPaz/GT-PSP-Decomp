/* GT PSP EBOOT 0x0008693c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0008693c(void *object1, void *object2)
{
  s32 state;
  state = gen_callee_ce08fb_00331fd8(object1, object2);
  return (u8) (state == 0);
}
