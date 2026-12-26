/* GT PSP EBOOT 0x0009454c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0009454c(void *object1, u32 value2)
{
  s32 state;
  state = gen_callee_8e3384_000f4a14(object1, value2);
  return (u8) (state == 1);
}
