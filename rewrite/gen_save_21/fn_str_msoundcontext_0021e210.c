/* GT PSP EBOOT 0x0021e210 - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_msoundcontext_0021e210(u32 value, u32 value2, s32 value3, GenObj_save_21_arg3_e84a84 *object4)
{
  GenFrame_0021e210 frame;
  GenObj_save_21_0021e210_ptr *entry;
  u32 result;
  (void) value;
  (void) value2;
  gen_callee_13ad27_0021e050(frame.f_30, gt_ptr_from_u32(value2));
  if (frame.f_30[0] == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a6a84);
  }
  gen_callee_5725f3_002579ec(frame.f_30);
  if (0 < value3)
  {
    entry = GT_LOAD_P(GenObj_save_21_0021e210_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a6a48);
    }
    result = gt_fpu_bits(GT_LOAD_FN(GenVfn_0021e210_1, GT_LOAD_P(GenVt_0021e210_ptr, entry->f_0)->f_54)(entry));
    gen_callee_ba0cbc_002b47b4(gt_fpu_from_bits(result), frame.f_30[0] + 0x14);
  }
  return;
}
