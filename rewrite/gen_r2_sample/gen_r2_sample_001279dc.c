/* GT PSP EBOOT 0x001279dc - leaf helper */
#include "gen_r2_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_r2_sample_001279dc(GenObj_r2_sample_arg0_27ed11 *value, u32 value2)
{
  GenObj_r2_sample_001279dc_ptr *entry;
  gen_callee_0031e35c(value2, value);
  entry = GT_LOAD_P(GenObj_r2_sample_001279dc_ptr, value->f_2c);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_001279dc_1, GT_LOAD_P(GenVt_001279dc_ptr, entry->f_0)->f_c)(entry, ((void *) GT_LOAD_P(GenObj_r2_sample_GenObjNest_001279dc_1, value->f_260)) + 0x40);
  }
  GT_LOAD_P(GenObj_r2_sample_GenObjNest_001279dc_1, value->f_260)->f_0 = 0;
  return;
}
