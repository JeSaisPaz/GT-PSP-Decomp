/* GT PSP EBOOT 0x0008f49c - leaf helper */
#include "gen_sg2_t5.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 gen_sg2_t5_0008f49c(GenObj_sg2_t5_arg0_a082c0 *value, void *object2)
{
  u32 result;
  result = 0;
  if (GT_LOAD_FN(GenVfn_0008f49c_1, value->f_30) != 0)
  {
    result = GT_LOAD_FN(GenVfn_0008f49c_1, value->f_30)(value->f_34, object2);
  }
  return result;
}
