/* GT PSP EBOOT 0x0022a328 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_22_0022a328(u32 value, u32 value2, s32 value3, GenObj_save_22_arg3_e632e3 *object4)
{
  u32 result;
  GenObj_save_22_0022a328_ptr *entry;
  (void) value;
  (void) value2;
  if (value3 != 1)
  {
    gen_callee_cd2cdf_003053c8(gen_data_004f2648, 0);
    return;
  }
  entry = GT_LOAD_P(GenObj_save_22_0022a328_ptr, object4->f_0);
  if (entry == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a8378);
  }
  result = GT_LOAD_FN(GenVfn_0022a328_1, GT_LOAD_P(GenVt_0022a328_ptr, entry->f_0)->f_3c)(entry);
  gen_callee_cd2cdf_003053c8(gen_data_004f2648, result);
  return;
}
