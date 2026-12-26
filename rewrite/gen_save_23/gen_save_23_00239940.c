/* GT PSP EBOOT 0x00239940 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_00239940(u32 value, u32 value2, s32 value3, GenObj_save_23_arg3_20cde0 *object4)
{
  GenFrame_00239940 frame;
  u32 result;
  u32 result2;
  GenObj_save_23_00239940_ptr *entry;
  u32 result3;
  (void) value;
  (void) value2;
  if (0 < value3)
  {
    gen_callee_d79b62_002398b0(frame.f_30, gt_ptr_from_u32(value2));
    if (GT_LOAD_P(GenObj_save_23_GenObjNest_00239940_1, frame.f_30[0]) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_arru8_004a98cc);
    }
    result3 = GT_LOAD_P(GenObj_save_23_GenObjNest_00239940_1, frame.f_30[0])->f_14;
    gen_callee_3403e7_002579ec(frame.f_30);
    entry = GT_LOAD_P(GenObj_save_23_00239940_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a9898);
    }
    result = GT_LOAD_FN(GenVfn_00239940_1, GT_LOAD_P(GenVt_00239940_ptr, entry->f_0)->f_dc)(entry, 0);
    entry = GT_LOAD_P(GenObj_save_23_00239940_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a9898);
    }
    result2 = GT_LOAD_FN(GenVfn_00239940_2, GT_LOAD_P(GenVt_00239940_ptr, entry->f_0)->f_d8)(entry);
    gen_callee_be3dab_00307154(result3, result, result2);
  }
  return;
}
