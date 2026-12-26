/* GT PSP EBOOT 0x00293b40 - leaf helper */
#include "r5_up79.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void *r5_up79_00293b40(void *source, GenObj_up79_arg1_13f2c0 *input)
{
  GenFrame_00293b40 frame;
  callee_00293a6c(frame.f_20, input->f_14 != '\0');
  callee_fdebd6_00272abc(source, frame.f_20);
  callee_3403e7_002579ec(frame.f_20);
  return source;
}
