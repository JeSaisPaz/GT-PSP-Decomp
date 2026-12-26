/* GT PSP EBOOT 0x0028148c - leaf helper */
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

void r5_up29_0028148c(GenObj_up29_arg0_6b3770 *object, u32 value2)
{
  gen_callee_d357c2_00272acc(object);
  object->f_14 = value2;
  GT_STORE_P(object->f_0 , gen_tbl_004b4578);
  return;
}
