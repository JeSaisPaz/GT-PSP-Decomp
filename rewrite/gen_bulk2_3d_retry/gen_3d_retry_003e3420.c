/* GT PSP EBOOT 0x003e3420 - leaf helper */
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

u32 gen_3d_retry_003e3420(GenObj_3d_retry_arg0_3b47f1 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004c5628);
  if (object->f_24 != 0)
  {
    gen_callee_d11711_00257930(GT_LOAD_P(void, object->f_24_ptr));
  }
  gen_callee_583a63_00161a3c(object);
  return gen_callee_5f5d22_00257c54(object, 0x3c, 4);
}
