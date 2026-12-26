/* GT PSP EBOOT 0x00281980 - leaf helper */
#include "gen_bulk2_26_c.h"

void gen_26_c_00281980(u32 value, u32 value2, s32 value3, GenObj_26_c_arg3_cadaa9 *object4)
{
  GenFrame_00281980 frame;
  u32 result;
  GenObj_26_c_00281980_ptr *entry;
  (void) value;
  (void) value2;
  if (value3 == 1)
  {
    gen_callee_00281940(frame.f_20, gt_ptr_from_u32(value2));
    if (frame.f_20[0] == 0)
    {
      gen_callee_00257b7c(gen_arru8_004ad850);
    }
    entry = GT_LOAD_P(GenObj_26_c_00281980_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_004ad81c);
    }
    result = GT_LOAD_FN(GenVfn_00281980_1, GT_LOAD_P(GenVt_00281980_ptr, entry->f_0)->f_3c)(entry);
    gen_callee_002815d8(frame.f_20[0], result);
    gen_callee_002579ec(frame.f_20);
  }
  return;
}
