/* GT PSP EBOOT 0x002775b4 - leaf helper */
#include "r5_up47.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up47_002775b4(u8 *value)
{
  GenFrame_002775b4 frame;
  gen_callee_05f853_002596d0(value);
  gen_callee_483c83_002780e0(frame.f_20, gen_arrs32_004f2ed8);
  if (((void *) (value + 0x14)) != frame.f_20)
  {
    gen_callee_421647_00257ad8(value + 0x14, frame.f_20[0]);
  }
  return gen_callee_3403e7_002579ec(frame.f_20);
}
