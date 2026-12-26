/* GT PSP EBOOT 0x0023d2c4 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *gen_save_23_0023d2c4(void *value, u32 value2, GenObj_save_23_arg2_b77f77 *object3)
{
  GenFrame_0023d2c4 frame;
  u32 result;
  GenObj_save_23_0023d2c4_ptr *entry;
  entry = GT_LOAD_P(GenObj_save_23_0023d2c4_ptr, object3->f_0);
  if (entry == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a9b98);
  }
  result = GT_LOAD_FN(GenVfn_0023d2c4_1, GT_LOAD_P(GenVt_0023d2c4_ptr, entry->f_0)->f_3c)(entry);
  gen_callee_4abda2_0023d258(frame.f_20, value2, result);
  gen_callee_fdebd6_00272abc(value, frame.f_20);
  gen_callee_3403e7_002579ec(frame.f_20);
  return value;
}
