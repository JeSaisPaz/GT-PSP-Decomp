/* GT PSP EBOOT 0x002c97f4 - leaf helper */
#include "r5_up111.h"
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

void r5_up111_002c97f4(u32 source, GenObj_up111_arg1_dd8b07 *input)
{
  s32 status;
  (void) source;
  status = input->f_d0;
  input->f_d0_u32 = 0;
  if (status == 0)
  {
    return;
  }
  callee_a875ed_003304e0(((void *) input) + 0x80);
  input->f_d4 = 0;
  callee_bdf83c_0033057c(((void *) input) + 0x80);
  callee_0031799c(status);
  return;
}
