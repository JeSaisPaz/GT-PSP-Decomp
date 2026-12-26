/* GT PSP EBOOT 0x002c108c - leaf helper */
#include "r5_up103.h"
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

u32 r5_up103_002c108c(GenObj_up103_arg0_1a5482 *source, s32 input)
{
  callee_003304e0(((void *) source) + 8);
  source->f_25e4 = source->f_25e4 + input;
  return callee_bdf83c_0033057c(((void *) source) + 8);
}
