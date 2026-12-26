/* GT PSP EBOOT 0x002885d0 - leaf helper */
#include "r5_up36.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up36_002885d0(GenObj_up36_arg0_839ba7 *source, u32 input, void *target)
{
  s32 status;
  status = source->f_30;
  if (status == 0)
  {
    callee_00257b7c(gen_str_004adcc0);
  }
  callee_0028c644(status, input, target);
  return;
}
