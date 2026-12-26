/* GT PSP EBOOT 0x0029deac - leaf helper */
#include "r5_up86.h"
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

void r5_up86_0029deac(void *value, GenObj_up86_arg1_cd63f9 *object2)
{
  GenFrame_0029deac frame;
  gen_callee_6428d7_0029dde8(value, &frame.f_20);
  object2->f_0 = frame.f_20;
  object2->f_4 = frame.f_1c;
  return;
}
