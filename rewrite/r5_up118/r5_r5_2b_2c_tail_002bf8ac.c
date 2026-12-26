/* GT PSP EBOOT 0x002bf8ac - leaf helper */
#include "r5_up118.h"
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

u32 r5_r5_2b_2c_tail_002bf8ac(GenObj_r5_2b_2c_tail_arg0_2f43cb *source)
{
  u32 outcome;
  outcome = 0xffffffff;
  callee_003304e0(((void *) source) + 0x18c);
  if (source->f_1b4 != '\0')
  {
    callee_002bf81c(source);
    outcome = callee_002bedec(source);
  }
  callee_0033057c(((void *) source) + 0x18c);
  return outcome;
}
