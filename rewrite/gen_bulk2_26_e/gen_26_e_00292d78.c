/* GT PSP EBOOT 0x00292d78 - leaf helper */
#include "gen_bulk2_26_e.h"

u32 gen_26_e_00292d78(GenObj_26_e_arg0_b39130 *value, u8 *object2, u32 value3, GenObj_26_e_arg3_189c46 *object4)
{
  GenFrame_00292d78 frame;
  s8 word;
  u32 result;
  GenObj_26_e_00292d78_ptr *entry;
  (void) value3;
  entry = GT_LOAD_P(GenObj_26_e_00292d78_ptr, object4->f_0);
  word = value->f_14;
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ae1e8);
  }
  result = GT_LOAD_FN(GenVfn_00292d78_1, GT_LOAD_P(GenVt_00292d78_ptr, entry->f_0)->f_4c)(entry);
  gen_callee_00281b1c(frame.f_20, ((s32) word) << (result & 0x1f));
  if (((void *) object2) != frame.f_20)
  {
    gen_callee_00257ad8(object2, frame.f_20[0]);
  }
  return gen_callee_002579ec(frame.f_20);
}
