/* GT PSP EBOOT 0x003e2200 - leaf helper */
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

void gen_3d_retry_003e2200(GenObj_3d_retry_arg0_326c15 *value, GenObj_3d_retry_arg1_9d3597 *value2)
{
  if (((void *) value2) != (((void *) value) + 0x140))
  {
    gen_callee_b4dba1_001601c4(((void *) value) + 0x140, value2);
    value->f_150 = value2->f_10;
  }
  return;
}
