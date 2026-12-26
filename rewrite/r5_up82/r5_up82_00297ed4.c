/* GT PSP EBOOT 0x00297ed4 - leaf helper */
#include "r5_up82.h"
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

void r5_up82_00297ed4(GenObj_up82_arg0_616c33 *source, u32 input, u32 target)
{
  s32 status;
  callee_a875ed_003304e0(((void *) source) + 0x4c);
  status = source->f_38;
  if (status == 0)
  {
    callee_c7890d_00257b7c(gen_str_004ae570);
  }
  callee_00278ba8(status, input, target);
  callee_bdf83c_0033057c(((void *) source) + 0x4c);
  return;
}
