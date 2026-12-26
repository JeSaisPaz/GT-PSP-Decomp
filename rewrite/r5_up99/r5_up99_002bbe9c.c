/* GT PSP EBOOT 0x002bbe9c - leaf helper */
#include "r5_up99.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

u32 r5_up99_002bbe9c(s32 value, u32 value2)
{
  s32 state;
  gen_callee_763173_003304e0(value + 0xc);
  state = gen_callee_f88959_0031bbac(value, value2);
  if (state != 0)
  {
    gen_callee_2e8f0f_0031ba64(value, value2);
    gen_callee_283ca5_002bbdd0(value, value2);
  }
  return gen_callee_811320_0033057c(value + 0xc);
}
