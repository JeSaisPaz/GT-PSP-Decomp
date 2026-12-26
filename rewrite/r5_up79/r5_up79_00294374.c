/* GT PSP EBOOT 0x00294374 - leaf helper */
#include "r5_up79.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up79_00294374(s32 source, s32 input)
{
  if ((source == 1) && (input == 0xffff))
  {
    callee_0028e114(gen_arru32_004fb6b0, gen_str_004ae330, 0x24, gen_code_00294344, gen_code_0029773c, gen_code_00294368);
    return;
  }
  return;
}
