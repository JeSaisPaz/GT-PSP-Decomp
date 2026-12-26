/* GT PSP EBOOT 0x000c1740 - leaf helper */
#include "gen_r2_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 gen_r2_sample_000c1740(GenObj_r2_sample_GenObjNest_000c1740_1 *value)
{
  return GT_LOAD_P(GenObj_r2_sample_arg0_5f5451, value->f_4)->f_4;
}
