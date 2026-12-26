/* GT PSP EBOOT 0x0021ad00 - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_21_0021ad00(u32 value, s32 value2, GenObj_save_21_arg2_909874 *object3)
{
  s32 state;
  GenObj_save_21_0021ad00_ptr *entry;
  (void) value;
  if (value2 < 1)
  {
    return;
  }
  entry = GT_LOAD_P(GenObj_save_21_0021ad00_ptr, object3->f_0);
  if (entry == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a6480);
  }
  state = GT_LOAD_FN(GenVfn_0021ad00_1, GT_LOAD_P(GenVt_0021ad00_ptr, entry->f_0)->f_30)(entry);
  if (state == 0)
  {
    return;
  }
  return;
}
