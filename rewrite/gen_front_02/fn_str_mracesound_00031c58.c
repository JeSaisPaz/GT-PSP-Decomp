/* GT PSP EBOOT 0x00031c58 - leaf helper */
#include "gen_front_02.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_mracesound_00031c58(u32 value, u32 value2, s32 value3, GenObj_front02_arg3_ff4e4b *object4)
{
  GenFrame_00031c58 frame;
  u8 result;
  GenObj_front02_00031c58_ptr *entry;
  (void) value;
  (void) value2;
  if (0 < value3)
  {
    gen_callee_00031bd8(frame.f_20, gt_ptr_from_u32(value2));
    if (GT_LOAD_P(GenObj_front02_GenObjNest_00031c58_1, frame.f_20[0]) == 0)
    {
      gen_callee_00257b7c(gen_str_004977b8);
    }
    entry = GT_LOAD_P(GenObj_front02_00031c58_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_00497798);
    }
    result = GT_LOAD_FN(GenVfn_00031c58_1, GT_LOAD_P(GenVt_00031c58_ptr, entry->f_0)->f_30)(entry);
    GT_LOAD_P(GenObj_front02_GenObjNest_00031c58_1, frame.f_20[0])->f_19 = result;
    gen_callee_002579ec(frame.f_20);
  }
  return;
}
