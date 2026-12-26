/* GT PSP EBOOT 0x002938d4 - leaf helper */
#include "gen_bulk2_26_e.h"

void gen_26_e_002938d4(u32 value, u32 value2, s32 value3, GenObj_26_e_arg3_082563 *object4)
{
  GenFrame_002938d4 frame;
  s32 state;
  GenObj_26_e_002938d4_ptr *entry;
  (void) value;
  (void) value2;
  if (value3 == 1)
  {
    gen_callee_00293894(frame.f_20, gt_ptr_from_u32(value2));
    if (GT_LOAD_P(GenObj_26_e_GenObjNest_002938d4_1, frame.f_20[0]) == 0)
    {
      gen_callee_00257b7c(gen_str_004ae308);
    }
    entry = GT_LOAD_P(GenObj_26_e_002938d4_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_004ae298);
    }
    state = GT_LOAD_FN(GenVfn_002938d4_1, GT_LOAD_P(GenVt_002938d4_ptr, entry->f_0)->f_30)(entry);
    GT_LOAD_P(GenObj_26_e_GenObjNest_002938d4_1, frame.f_20[0])->f_14 = state != 0;
    gen_callee_002579ec(frame.f_20);
  }
  return;
}
