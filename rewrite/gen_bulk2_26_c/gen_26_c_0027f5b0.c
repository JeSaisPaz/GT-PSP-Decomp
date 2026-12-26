/* GT PSP EBOOT 0x0027f5b0 - leaf helper */
#include "gen_bulk2_26_c.h"

u32 gen_26_c_0027f5b0(GenObj_26_c_arg0_f809e4 *value, u8 *object2, u32 value3, GenObj_26_c_arg3_d7aee9 *object4)
{
  GenFrame_0027f5b0 frame;
  GenObj_26_c_0027f5b0_ptr *entry;
  u32 result;
  u32 result2;
  u64 result3;
  (void) value3;
  entry = GT_LOAD_P(GenObj_26_c_0027f5b0_ptr, object4->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ad68c);
  }
  GT_LOAD_FN(GenVfn_0027f5b0_1, GT_LOAD_P(GenVt_0027f5b0_ptr, entry->f_0)->f_40)(entry);
  entry = GT_LOAD_P(GenObj_26_c_0027f5b0_ptr, object4->f_0);
  result = value->f_18;
  result2 = value->f_1c;
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ad68c);
  }
  result3 = GT_LOAD_FN(GenVfn_0027f5b0_1, GT_LOAD_P(GenVt_0027f5b0_ptr, entry->f_0)->f_40)(entry);
  result3 = gen_callee_0036b518(result, result2, (s32) result3, (s32) (((u64) result3) >> 0x20));
  gen_callee_0027f160(frame.f_30, result3);
  if (((void *) object2) != frame.f_30)
  {
    gen_callee_00257ad8(object2, frame.f_30[0]);
  }
  return gen_callee2_002579ec(frame.f_30);
}
