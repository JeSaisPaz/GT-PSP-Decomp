/* GT PSP EBOOT 0x0022f644 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_22_0022f644(u32 value, u32 value2, s32 value3, GenObj_save_22_arg3_73b2ea *object4)
{
  GenFrame_0022f644 frame;
  GenObj_save_22_0022f644_ptr *entry;
  u64 result;
  (void) value;
  if (0 < value3)
  {
    entry = GT_LOAD_P(GenObj_save_22_0022f644_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a8c6c);
    }
    result = GT_LOAD_FN(GenVfn_0022f644_1, GT_LOAD_P(GenVt_0022f644_ptr, entry->f_0)->f_40)(entry);
    frame.f_2c = gen_callee_9c80ff_00317740((s32) result, (s32) (((u64) result) >> 0x20));
    frame.f_20 = frame.f_2c;
    gen_callee_4c6ed1_0022f604(&frame.f_30, value2);
    if (GT_LOAD_P(GenObj_save_22_GenObjNest_0022f644_1, frame.f_30) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a8cec);
    }
    GT_LOAD_P(GenObj_save_22_GenObjNest_0022f644_1, frame.f_30)->f_14 = frame.f_2c;
    gen_callee_3403e7_002579ec(&frame.f_30);
  }
  return;
}
