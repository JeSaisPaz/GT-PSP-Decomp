/* GT PSP EBOOT 0x002916c4 - leaf helper */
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

u32 r5_up77_002916c4(GenObj_up77_arg0_6b3770 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004ba0e0);
  if (object->f_14 != 0)
  {
    gen_callee_8940b3_00331254(object->f_14);
  }
  gen_callee_cf9bd4_002740b0(object);
  return gen_callee_5f5d22_00257c54(object, 0x24, 4);
}
