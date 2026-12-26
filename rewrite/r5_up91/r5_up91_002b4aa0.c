/* GT PSP EBOOT 0x002b4aa0 - leaf helper */
#include "r5_up91.h"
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

void r5_up91_002b4aa0(s32 *object)
{
  s32 result;
  if (gen_data_004fb980 == 0)
  {
    result = gen_callee_be4eff_0035e344(0x40e0);
    gen_callee_267f19_002cf1e0(result);
    gen_data_004fb980 = result;
  }
  *object = gen_data_004fb980;
  return;
}
