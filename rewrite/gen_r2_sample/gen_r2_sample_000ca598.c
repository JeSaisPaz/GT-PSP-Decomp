/* GT PSP EBOOT 0x000ca598 - leaf helper */
#include "gen_r2_sample.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

float gen_r2_sample_000ca598(GenObj_r2_sample_GenObjNest_000ca598_1 *value)
{
  return (GT_LOAD_P(GenObj_r2_sample_GenObjNest_000ca598_2, value->f_4)->f_c * value->f_c) + (GT_LOAD_P(GenObj_r2_sample_GenObjNest_000ca598_2, value->f_8)->f_c * value->f_10);
}
