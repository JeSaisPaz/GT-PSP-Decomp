/* GT PSP EBOOT 0x0023b258 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_0023b258(u32 value, s32 value2, GenObj_save_23_arg2_d37562 *object3)
{
  u32 result;
  GenObj_save_23_0023b258_ptr *entry;
  (void) value;
  if (value2 < 1)
  {
    return;
  }
  entry = GT_LOAD_P(GenObj_save_23_0023b258_ptr, object3->f_0);
  if (entry == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a9a48);
  }
  result = GT_LOAD_FN(GenVfn_0023b258_1, GT_LOAD_P(GenVt_0023b258_ptr, entry->f_0)->f_3c)(entry);
  gen_callee_3f4739_0031d404(result);
  return;
}
