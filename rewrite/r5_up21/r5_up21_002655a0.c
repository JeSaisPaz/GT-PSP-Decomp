/* GT PSP EBOOT 0x002655a0 - leaf helper */
#include "r5_up21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"

void r5_up21_002655a0(s32 source, s32 input)
{
  if ((source == 1) && (input == 0xffff))
  {
    callee_0028e114(gen_arru32_004fb30c, gen_str_004ac454, 0x18, gen_code_00265560, gen_code_00266b5c, gen_code_00265584);
    return;
  }
  return;
}
