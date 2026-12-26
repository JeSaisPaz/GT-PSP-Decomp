/* GT PSP EBOOT 0x00291aec - leaf helper */
#include "r5_up77.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

void r5_up77_00291aec(GenObj_up77_arg0_007e5f *object, GenObj_up77_arg1_13f2c0 *value2)
{
  gen_callee_b94d77_002742d8(object, value2);
  object->f_14 = value2->f_14;
  GT_STORE_P(object->f_0 , gen_tbl_004ce1a8);
  return;
}
