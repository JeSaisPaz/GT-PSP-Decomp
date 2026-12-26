/* GT PSP EBOOT 0x0021e090 - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_msoundcontext_0021e090(u32 value, u32 value2, s32 value3, GenObj_save_21_arg3_870d50 *object4)
{
  GenFrame_0021e090 frame;
  u32 result;
  GenObj_save_21_0021e090_ptr *entry;
  u32 result2;
  (void) value;
  (void) value2;
  gen_callee_13ad27_0021e050(frame.f_30, gt_ptr_from_u32(value2));
  if (frame.f_30[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a6a84);
  }
  gen_callee_5725f3_002579ec(frame.f_30);
  if (1 < value3)
  {
    entry = GT_LOAD_P(GenObj_save_21_0021e090_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a6a48);
    }
    result2 = gt_fpu_bits(GT_LOAD_FN(GenVfn_0021e090_1_f, GT_LOAD_P(GenVt_0021e090_ptr, entry->f_0)->f_54)(entry));
    entry = GT_LOAD_P(GenObj_save_21_0021e090_ptr, object4->f_4);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a6a48);
    }
    result = GT_LOAD_FN(GenVfn_0021e090_1, GT_LOAD_P(GenVt_0021e090_ptr, entry->f_0)->f_30)(entry);
    gen_callee_ce4c98_002b47c0(gt_fpu_from_bits(result2), frame.f_30[0] + 0x14, result);
  }
  return;
}
