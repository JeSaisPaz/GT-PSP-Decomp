/* GT PSP EBOOT 0x0023b3cc - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *gen_save_23_0023b3cc(void *value, s32 value2, GenObj_save_23_arg2_f72565 *object3)
{
  GenFrame_0023b3cc frame;
  u32 result;
  GenObj_save_23_0023b3cc_ptr *entry;
  u32 result2;
  entry = GT_LOAD_P(GenObj_save_23_0023b3cc_ptr, object3->f_0);
  if (entry == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a9a48);
  }
  result = GT_LOAD_FN(GenVfn_0023b3cc_1, GT_LOAD_P(GenVt_0023b3cc_ptr, entry->f_0)->f_3c)(entry);
  result2 = gen_callee_c9236e_0031d410(value2 + 0x14, result);
  gen_callee_be5e01_00281b1c(frame.f_20, result2);
  gen_callee_fdebd6_00272abc(value, frame.f_20);
  gen_callee_3403e7_002579ec(frame.f_20);
  return value;
}
