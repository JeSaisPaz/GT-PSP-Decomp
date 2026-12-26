/* GT PSP EBOOT 0x00282078 - leaf helper */
#include "gen_bulk2_26_c.h"

u32 gen_26_c_00282078(GenObj_26_c_arg0_5c4f79 *value, u8 *object2, u32 value3, GenObj_26_c_arg3_0614aa *object4)
{
  GenFrame_00282078 frame;
  s32 result;
  GenObj_26_c_00282078_ptr *entry;
  s32 word;
  float fvalue;
  (void) value3;
  word = value->f_14;
  entry = GT_LOAD_P(GenObj_26_c_00282078_ptr, object4->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ad81c);
  }
  result = GT_LOAD_FN(GenVfn_00282078_1, GT_LOAD_P(GenVt_00282078_ptr, entry->f_0)->f_3c)(entry);
  fvalue = (float) gen_callee_00363720((float) word, (float) result);
  gen_callee_00281b1c(frame.f_30, (s32) fvalue);
  if (((void *) object2) != frame.f_30)
  {
    gen_callee_00257ad8(object2, frame.f_30[0]);
  }
  return gen_callee2_002579ec(frame.f_30);
}
