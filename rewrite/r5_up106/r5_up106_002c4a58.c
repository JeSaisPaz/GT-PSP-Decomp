/* GT PSP EBOOT 0x002c4a58 - leaf helper */
#include "r5_up106.h"
#include "../include/gt_fpu.h"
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

void r5_up106_002c4a58(float source_f)
{
  u32 source = gt_fpu_bits(source_f);
  u32 outcome;
  if (gen_u8_004fbf99 == '\0')
  {
    gen_u8_004fbf98 = 1;
    return;
  }
  callee_003304e0(gen_arru8_004fbf6c);
  outcome = callee_002e7954();
  callee_002d5784(outcome);
  callee_002b5c48();
  callee_002d55a0();
  callee_002b5a9c();
  callee_0033057c(gen_arru8_004fbf6c);
  callee_002d56a0(gt_fpu_from_bits(source));
  callee_002b5610();
  return;
}
