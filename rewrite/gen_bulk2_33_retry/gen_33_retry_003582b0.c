/* GT PSP EBOOT 0x003582b0 - leaf helper */
#include "gen_bulk2_33_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 gen_33_retry_003582b0(s32 *object)
{
  s32 offset;
  offset = *object;
  if (offset == 0)
  {
    offset = gen_callee_311373_0035c804(gen_arrs32_0056a110, 1);
    offset = offset + 1;
    *object = offset;
  }
  return offset + (-1);
}
