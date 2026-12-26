/* GT PSP EBOOT 0x00291f7c - leaf helper */
#include "gen_bulk2_26_d.h"

void gen_26_d_00291f7c(u32 value, u32 value2, s32 value3, GenObj_26_d_arg3_2da6d9 *object4)
{
  GenFrame_00291f7c frame;
  u32 result;
  GenObj_26_d_00291f7c_ptr *entry;
  (void) value;
  (void) value2;
  if (value3 == 1)
  {
    gen_callee_00291efc(frame.f_20, gt_ptr_from_u32(value2));
    if (frame.f_20[0] == 0)
    {
      gen_callee_00257b7c(gen_str_004ae21c);
    }
    entry = GT_LOAD_P(GenObj_26_d_00291f7c_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_004ae1e8);
    }
    result = GT_LOAD_FN(GenVfn_00291f7c_1, GT_LOAD_P(GenVt_00291f7c_ptr, entry->f_0)->f_34)(entry);
    gen_callee_00291bb8(frame.f_20[0], result);
    gen_callee2_002579ec(frame.f_20);
  }
  return;
}
