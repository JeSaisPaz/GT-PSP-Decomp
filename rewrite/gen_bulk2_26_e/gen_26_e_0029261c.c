/* GT PSP EBOOT 0x0029261c - leaf helper */
#include "gen_bulk2_26_e.h"

u32 gen_26_e_0029261c(GenObj_26_e_arg0_b39130 *value, u8 *object2, u32 value3, GenObj_26_e_arg3_121b23 *object4)
{
  GenFrame_0029261c frame;
  s8 word;
  s32 result;
  GenObj_26_e_0029261c_ptr *entry;
  float fvalue;
  (void) value3;
  word = value->f_14;
  entry = GT_LOAD_P(GenObj_26_e_0029261c_ptr, object4->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ae1e8);
  }
  result = GT_LOAD_FN(GenVfn_0029261c_1, GT_LOAD_P(GenVt_0029261c_ptr, entry->f_0)->f_34)(entry);
  fvalue = (float) gen_callee_00363720((float) ((s32) word), (float) result);
  gen_callee_00281b1c(frame.f_30, (s32) fvalue);
  if (((void *) object2) != frame.f_30)
  {
    gen_callee_00257ad8(object2, frame.f_30[0]);
  }
  return gen_callee_002579ec(frame.f_30);
}
