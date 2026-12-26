/* GT PSP EBOOT 0x0027f758 - leaf helper */
#include "gen_bulk2_26_c.h"

u32 gen_26_c_0027f758(GenObj_26_c_arg0_f809e4 *value, u8 *object2, u32 value3, GenObj_26_c_arg3_7e9a2c *object4)
{
  GenFrame_0027f758 frame;
  GenObj_26_c_0027f758_ptr *entry;
  u64 result;
  u64 result2;
  u64 result3;
  u64 result4;
  (void) value3;
  result = gen_callee_0036ae80(value->f_18, value->f_1c);
  entry = GT_LOAD_P(GenObj_26_c_0027f758_ptr, object4->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ad68c);
  }
  result2 = GT_LOAD_FN(GenVfn_0027f758_1, GT_LOAD_P(GenVt_0027f758_ptr, entry->f_0)->f_40)(entry);
  result4 = gen_callee_0036ae80((s32) result2, (s32) (((u64) result2) >> 0x20));
  result3 = gen_callee_0036283c((s32) result, (s32) (((u64) result) >> 0x20), (s32) result4, (s32) (((u64) result4) >> 0x20));
  result3 = gen_callee_0036b300((s32) result3, (s32) (((u64) result3) >> 0x20));
  gen_callee_0027f160(frame.f_30, result3);
  if (((void *) object2) != frame.f_30)
  {
    gen_callee_00257ad8(object2, frame.f_30[0]);
  }
  return gen_callee2_002579ec(frame.f_30);
}
