/* GT PSP EBOOT 0x0035972c - leaf helper */
#include "gen_bulk2_33_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_33_retry_0035972c(u32 value, u32 value2, s32 *object3)
{
  s32 state;
  state = *object3;
  while (state != 0)
  {
    object3 = ((void *) object3) + 4;
    gen_callee_cadf10_003596b0(value, value2, gt_ptr_from_u32(state));
    state = *object3;
  }

  return;
}
