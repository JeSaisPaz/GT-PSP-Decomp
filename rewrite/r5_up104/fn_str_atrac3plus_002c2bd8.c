/* GT PSP EBOOT 0x002c2bd8 - leaf helper */
#include "r5_up104.h"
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

u32 fn_str_atrac3plus_002c2bd8(u32 source, void *input)
{
  s32 status;
  s32 lock_status;
  s32 match_status;
  (void) source;
  status = callee_003778c4(input, gen_str_004b0744);
  if (((status == 0) || ((lock_status = callee_003778c4(input, gen_str_004b074c), lock_status == 0))) || ((match_status = callee_003778c4(input, gen_str_004b0758), match_status == 0)))
  {
    return 1;
  }
  return 0;
}
