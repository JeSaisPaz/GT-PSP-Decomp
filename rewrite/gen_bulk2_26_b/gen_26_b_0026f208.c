/* GT PSP EBOOT 0x0026f208 - leaf helper */
#include "gen_bulk2_26_b.h"

void gen_26_b_0026f208(u32 value, u32 value2, s32 value3, GenObj_26_b_arg3_7baad2 *object4)
{
  GenFrame_0026f208 frame;
  u32 result;
  GenObj_26_b_0026f208_ptr *entry;
  (void) value;
  (void) value2;
  if (value3 == 1)
  {
    gen_callee_0026f188(frame.f_20, gt_ptr_from_u32(value2));
    if (frame.f_20[0] == 0)
    {
      gen_callee_00257b7c(gen_str_004acbdc);
    }
    entry = GT_LOAD_P(GenObj_26_b_0026f208_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_004acba8);
    }
    result = GT_LOAD_FN(GenVfn_0026f208_1, GT_LOAD_P(GenVt_0026f208_ptr, entry->f_0)->f_38)(entry);
    gen_callee_0026ee44(frame.f_20[0], result);
    gen_callee2_002579ec(frame.f_20);
  }
  return;
}
