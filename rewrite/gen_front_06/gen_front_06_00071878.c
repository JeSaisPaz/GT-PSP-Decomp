/* GT PSP EBOOT 0x00071878 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_06_00071878(u32 *object)
{
  s32 state;
  state = gen_callee_8703ad_00067010(*object, 0);
  if (state == 0)
  {
    return state;
  }
  return gen_callee_164808_00067060(*object, 0);
}
