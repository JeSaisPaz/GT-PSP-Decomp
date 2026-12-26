/* GT PSP EBOOT 0x0027efb0 - leaf helper */
#include "gen_bulk2_26_c.h"

void gen_26_c_0027efb0(u32 value, u32 value2, s32 value3, GenObj_26_c_arg3_903c41 *object4)
{
  GenFrame_0027efb0 frame;
  GenObj_26_c_0027efb0_ptr *entry;
  u64 result;
  (void) value;
  if (value3 == 1)
  {
    gen_callee_0027ef70(frame.f_20, gt_ptr_from_u32(value2));
    if (frame.f_20[0] == 0)
    {
      gen_callee_00257b7c(gen_str_004ad6c0);
    }
    entry = GT_LOAD_P(GenObj_26_c_0027efb0_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_004ad68c);
    }
    result = GT_LOAD_FN(GenVfn_0027efb0_1, GT_LOAD_P(GenVt_0027efb0_ptr, entry->f_0)->f_40)(entry);
    gen_callee_0027ec24(frame.f_20[0], value2, (s32) result, (s32) (((u64) result) >> 0x20));
    gen_callee_002579ec(frame.f_20);
  }
  return;
}
