/* GT PSP EBOOT 0x001bb568 - leaf helper */
#include "gen_c2r3_sample.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_c2r3_sample_001bb568(float value_float, GenObj_c2r3_sample_arg1_97fdd7 *value2)
{
  u32 value = gt_fpu_bits(value_float);
  GenObj_c2r3_sample_001bb568_ptr *entry;
  gen_callee_003304e0(((void *) value2) + 0x2b0);
  entry = GT_LOAD_P(GenObj_c2r3_sample_001bb568_ptr, value2->f_264);
  value2->f_244 = value;
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_001bb568_1, GT_LOAD_P(GenVt_001bb568_ptr, entry->f_0)->f_6c)(entry, value_float);
  }
  gen_callee_0033057c(((void *) value2) + 0x2b0);
  return;
}
