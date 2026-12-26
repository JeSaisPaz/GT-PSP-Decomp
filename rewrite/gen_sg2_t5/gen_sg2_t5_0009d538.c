/* GT PSP EBOOT 0x0009d538 - leaf helper */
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

void gen_sg2_t5_0009d538(GenObj_sg2_t5_arg0_a2a9c7 *value, u32 value2, u32 value3)
{
  if (GT_LOAD_FN(GenVfn_0009d538_1, value->f_34) == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_0009d538_1, value->f_34)(value2, value3, value->f_38);
  return;
}
