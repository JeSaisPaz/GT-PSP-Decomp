/* GT PSP EBOOT 0x002977ac - leaf helper */
#include "r5_up81.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up81_002977ac(s32 source, s32 input)
{
  if ((source == 1) && (input == 0xffff))
  {
    callee_0028e114(gen_arru32_004fb6cc, gen_arru8_004ae4e8, 0x18, gen_code_00297774, gen_code_002978d0, gen_code_00297798);
    return;
  }
  return;
}
