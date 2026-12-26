/* GT PSP EBOOT 0x0022a128 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_22_0022a128(u32 value, u32 value2, s32 value3, GenObj_save_22_arg3_312276 *object4)
{
  void *handle;
  u32 result;
  GenObj_save_22_0022a128_ptr *entry;
  void *handle2;
  void *handle3;
  void *handle4;
  u32 result2;
  u32 result3;
  u32 result4;
  (void) value;
  (void) value2;
  handle = GT_LOAD_P(void, gen_ptr_004f2648);
  if (value3 < 4)
  {
    return;
  }
  entry = GT_LOAD_P(GenObj_save_22_0022a128_ptr, object4->f_0);
  if (entry == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a8378);
  }
  result = GT_LOAD_FN(GenVfn_0022a128_1, GT_LOAD_P(GenVt_0022a128_ptr, entry->f_0)->f_3c)(entry);
  gen_callee_9cd9f5_0030597c(handle, 0, result);
  handle2 = GT_LOAD_P(void, gen_ptr_004f2648);
  entry = GT_LOAD_P(GenObj_save_22_0022a128_ptr, object4->f_4);
  if (entry == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a8378);
  }
  result2 = GT_LOAD_FN(GenVfn_0022a128_1, GT_LOAD_P(GenVt_0022a128_ptr, entry->f_0)->f_3c)(entry);
  gen_callee_9cd9f5_0030597c(handle2, 1, result2);
  handle3 = GT_LOAD_P(void, gen_ptr_004f2648);
  entry = GT_LOAD_P(GenObj_save_22_0022a128_ptr, object4->f_8);
  if (entry == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a8378);
  }
  result3 = GT_LOAD_FN(GenVfn_0022a128_1, GT_LOAD_P(GenVt_0022a128_ptr, entry->f_0)->f_3c)(entry);
  gen_callee_9cd9f5_0030597c(handle3, 2, result3);
  handle4 = GT_LOAD_P(void, gen_ptr_004f2648);
  entry = GT_LOAD_P(GenObj_save_22_0022a128_ptr, object4->f_c);
  if (entry == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a8378);
  }
  result4 = GT_LOAD_FN(GenVfn_0022a128_1, GT_LOAD_P(GenVt_0022a128_ptr, entry->f_0)->f_3c)(entry);
  gen_callee_9cd9f5_0030597c(handle4, 3, result4);
  return;
}
