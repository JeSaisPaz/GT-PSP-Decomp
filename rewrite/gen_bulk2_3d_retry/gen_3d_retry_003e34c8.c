/* GT PSP EBOOT 0x003e34c8 - leaf helper */
#include "gen_bulk2_3d_retry.h"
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

u32 gen_3d_retry_003e34c8(GenObj_3d_retry_arg0_a31912 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004c35a8);
  gen_callee_583a63_00161a3c(object);
  return gen_callee_5f5d22_00257c54(object, 0x24, 4);
}
