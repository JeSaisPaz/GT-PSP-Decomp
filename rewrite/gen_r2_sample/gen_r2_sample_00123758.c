/* GT PSP EBOOT 0x00123758 - leaf helper */
#include "gen_r2_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void *gen_r2_sample_00123758(u32 value, u32 value2)
{
  GenObj_r2_sample_00123758_ptr *entry;
  (void) value;
  entry = gen_callee_00123120(gt_ptr_from_u32(value));
  return GT_LOAD_FN(GenVfn_00123758_1, GT_LOAD_P(GenVt_00123758_ptr, entry->f_0)->f_20)(entry, value2);
}
