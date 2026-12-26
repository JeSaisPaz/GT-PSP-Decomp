/* GT PSP EBOOT 0x00270abc - leaf helper */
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

s32 r5_up43_00270abc(s32 value, s32 *object2, u32 value3, u32 value4, u32 value5)
{
  s32 state;
  state = *object2;
  if (state == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004acc8c);
  }
  return gen_callee_bb7bdc_0025edc8(state, value + 0x14, value3, value4, value5);
}
