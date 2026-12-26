/* GT PSP EBOOT 0x0028c3a0 - leaf helper */
#include "r5_up38.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up38_0028c3a0(s32 source, s32 input)
{
  if ((source == 1) && (input == 0xffff))
  {
    callee_0028e114(gen_arru32_004fb5ec, gen_str_004addd4, 0x34, gen_code_0028c370, gen_code_0028c7c0, gen_code_0028c394);
    return;
  }
  return;
}
