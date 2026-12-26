/* GT PSP EBOOT 0x00358230 - leaf helper */
#include "gen_bulk2_33_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 gen_33_retry_00358230(void)
{
  if (gen_data_0056a118 == 0)
  {
    gen_callee_fab855_00358218();
    return gen_data_0056a118;
  }
  return gen_data_0056a118;
}
