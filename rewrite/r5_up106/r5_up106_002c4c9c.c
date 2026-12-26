/* GT PSP EBOOT 0x002c4c9c - leaf helper */
#include "r5_up106.h"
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

u32 r5_up106_002c4c9c(void)
{
  s32 outcome;
  u32 computed;
  outcome = callee_004161b8(gen_arru8_004fbfe4);
  computed = callee_003275e0(outcome * 0x120);
  return callee_00327760(gen_arrs32_004fbfc8, computed, outcome * 0x120, 0x120);
}
