/* GT PSP EBOOT 0x002c630c - leaf helper */
#include "r5_up108.h"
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

u32 fn_str_ms0_psp_game_002c630c(u32 source, s32 input, s32 target)
{
  u32 outcome;
  (void) source;
  outcome = 0x80001000;
  if ((input != 0) && (target != 0))
  {
    outcome = callee_002b9d54();
    callee_0033367c(gt_ptr_from_u32(input), target, gen_str_004b09a4, gen_str_004b09ac, outcome);
    outcome = 0;
  }
  return outcome;
}
