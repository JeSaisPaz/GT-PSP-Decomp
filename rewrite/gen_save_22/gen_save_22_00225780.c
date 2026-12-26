/* GT PSP EBOOT 0x00225780 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_22_00225780(u32 value, s32 value2, GenObj_save_22_arg2_317a94 *object3)
{
  s32 offset;
  s32 result;
  GenObj_save_22_00225780_ptr *entry;
  (void) value;
  if (value2 < 2)
  {
    return;
  }
  entry = GT_LOAD_P(GenObj_save_22_00225780_ptr, object3->f_0);
  if (entry == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a79d8);
  }
  offset = GT_LOAD_FN(GenVfn_00225780_1, GT_LOAD_P(GenVt_00225780_ptr, entry->f_0)->f_3c)(entry);
  entry = GT_LOAD_P(GenObj_save_22_00225780_ptr, object3->f_4);
  if (entry == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a79d8);
  }
  result = GT_LOAD_FN(GenVfn_00225780_1, GT_LOAD_P(GenVt_00225780_ptr, entry->f_0)->f_3c)(entry);
  gen_callee_6957ec_002b5894(offset + (result * 0x400));
  return;
}
