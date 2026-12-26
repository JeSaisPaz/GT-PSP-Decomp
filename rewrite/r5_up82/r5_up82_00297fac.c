/* GT PSP EBOOT 0x00297fac - leaf helper */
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

u32 r5_up82_00297fac(GenObj_up82_arg0_616c33 *source, u32 input)
{
  s32 status;
  callee_a875ed_003304e0(((void *) source) + 0x4c);
  status = source->f_38;
  if (status == 0)
  {
    callee_c7890d_00257b7c(gen_str_004ae570);
  }
  callee_00279e18(status, input);
  return callee_bdf83c_0033057c(((void *) source) + 0x4c);
}
