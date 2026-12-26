/* GT PSP EBOOT 0x00281bf0 - leaf helper */
#include "r5_up29.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void *r5_up29_00281bf0(void *value, GenObj_up29_arg1_4a082b *value2)
{
  GenFrame_00281bf0 frame;
  gen_callee_be5e01_00281b1c(frame.f_20, value2->f_14);
  gen_callee_fdebd6_00272abc(value, frame.f_20);
  gen_callee_3403e7_002579ec(frame.f_20);
  return value;
}
