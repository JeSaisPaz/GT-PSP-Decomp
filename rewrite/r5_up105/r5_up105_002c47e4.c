/* GT PSP EBOOT 0x002c47e4 - leaf helper */
#include "r5_up105.h"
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

void r5_up105_002c47e4(void)
{
  u32 outcome;
  gen_u8_004fbf99 = 0;
  callee_0031799c(gen_data_004fbf9c);
  gen_data_004fbf9c = 0;
  while (gen_u8_004fbf98 == '\0')
  {
    callee_0032afdc(0xffffffff, 0xffffffff);
  }

  outcome = callee_002e7954();
  callee_002d5784(outcome);
  callee_002d5404();
  callee_0032ae2c(gen_arrs32_004fbf30);
  callee_0032ae2c(gen_arrs32_004fbf44);
  callee_0032ae2c(gen_arrs32_004fbf58);
  return;
}
