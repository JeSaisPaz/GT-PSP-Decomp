/* GT PSP EBOOT 0x0021bf94 - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_21_0021bf94(u32 value, s32 value2, GenObj_save_21_arg2_7eb8a9 *object3)
{
  void *handle;
  GenObj_save_21_0021bf94_ptr *entry;
  u32 result;
  (void) value;
  if (value2 < 1)
  {
    return;
  }
  handle = gen_callee_39cc9e_002bf2a4();
  entry = GT_LOAD_P(GenObj_save_21_0021bf94_ptr, object3->f_0);
  if (entry == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a66b4);
  }
  result = gt_fpu_bits(GT_LOAD_FN(GenVfn_0021bf94_1, GT_LOAD_P(GenVt_0021bf94_ptr, entry->f_0)->f_54)(entry));
  gen_callee_2e5e0e_002bf37c(gt_fpu_from_bits(result), handle);
  return;
}
