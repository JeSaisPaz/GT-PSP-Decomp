/* GT PSP EBOOT 0x000e3154 - leaf helper */
#include "gen_r2_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 gen_r2_sample_000e3154(GenObj_r2_sample_GenObjNest_000e3154_1 *value)
{
  u32 result;
  if (value->f_8 == 0)
  {
    return 0xffffffff;
  }
  result = gen_callee_000d61c8(value->f_8, value->f_4);
  return result;
}
