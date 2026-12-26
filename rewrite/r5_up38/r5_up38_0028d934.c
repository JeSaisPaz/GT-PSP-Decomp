/* GT PSP EBOOT 0x0028d934 - leaf helper */
#include "r5_up38.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r5_up38_0028d934(GenObj_up38_arg0_5c4f79 *source, u32 input)
{
  s32 status;
  callee_002594a0(source, input);
  status = source->f_14;
  if (status == 0)
  {
    callee_00257b7c(gen_str_004adea8);
  }
  return callee_00277e18(status, input);
}
