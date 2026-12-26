/* GT PSP EBOOT 0x00271410 - leaf helper */
#include "r5_up43.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up43_00271410(s32 value, void *value2, s32 *object3)
{
  s32 state;
  state = *object3;
  if (state == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004acd54);
  }
  gen_callee_b5cd64_00275dd4(state, value2, value + 0x14, value + 0x18);
  return;
}
