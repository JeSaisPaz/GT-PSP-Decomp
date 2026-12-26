/* GT PSP EBOOT 0x001b1140 - leaf helper */
#include "gen_c2r3_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_c2r3_sample_001b1140(GenObj_c2r3_sample_arg0_884c36 *value)
{
  GenObj_c2r3_sample_001b1140_ptr *entry;
  gen_callee_0020c9ec(value);
  for (entry = GT_LOAD_P(GenObj_c2r3_sample_001b1140_ptr, value->f_84); entry != 0; entry = GT_LOAD_P(GenObj_c2r3_sample_001b1140_ptr, entry->f_54))
  {
    GT_LOAD_FN(GenVfn_001b1140_1, GT_LOAD_P(GenVt_001b1140_ptr, entry->f_0)->f_1b4)(entry);
  }

  return;
}
