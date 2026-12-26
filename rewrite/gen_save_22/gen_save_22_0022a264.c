/* GT PSP EBOOT 0x0022a264 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_22_0022a264(u32 value, u32 value2, s32 value3, GenObj_save_22_arg3_c27338 *object4)
{
  void *handle;
  u32 result;
  u32 result2;
  GenObj_save_22_0022a264_ptr *entry;
  (void) value;
  (void) value2;
  handle = GT_LOAD_P(void, gen_ptr_004f2648);
  if (value3 < 2)
  {
    return;
  }
  entry = GT_LOAD_P(GenObj_save_22_0022a264_ptr, object4->f_0);
  if (entry == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a8378);
  }
  result = GT_LOAD_FN(GenVfn_0022a264_1, GT_LOAD_P(GenVt_0022a264_ptr, entry->f_0)->f_3c)(entry);
  entry = GT_LOAD_P(GenObj_save_22_0022a264_ptr, object4->f_4);
  if (entry == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a8378);
  }
  result2 = GT_LOAD_FN(GenVfn_0022a264_1, GT_LOAD_P(GenVt_0022a264_ptr, entry->f_0)->f_3c)(entry);
  gen_callee_9cd9f5_0030597c(handle, result, result2);
  return;
}
