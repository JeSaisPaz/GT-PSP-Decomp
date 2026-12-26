/* GT PSP EBOOT 0x002b30a4 - leaf helper */
#include "r5_up90.h"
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

void fn_str_mdeclvalue_002b30a4(GenObj_up90_arg0_d03d33 *source, u32 input)
{
  s32 status;
  status = source->f_c;
  if (status == 0)
  {
    callee_00257b7c(gen_str_004b0250);
  }
  callee_002aa4e4(status, input);
  return;
}
