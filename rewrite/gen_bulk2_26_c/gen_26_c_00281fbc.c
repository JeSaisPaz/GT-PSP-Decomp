/* GT PSP EBOOT 0x00281fbc - leaf helper */
#include "gen_bulk2_26_c.h"
#include "../include/gt_div.h"

u32 gen_26_c_00281fbc(GenObj_26_c_arg0_5c4f79 *value, u8 *object2, u32 value3, GenObj_26_c_arg3_072dbd *object4)
{
  GenFrame_00281fbc frame;
  s32 result;
  GenObj_26_c_00281fbc_ptr *entry;
  s32 word;
  (void) value3;
  entry = GT_LOAD_P(GenObj_26_c_00281fbc_ptr, object4->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ad81c);
  }
  GT_LOAD_FN(GenVfn_00281fbc_1, GT_LOAD_P(GenVt_00281fbc_ptr, entry->f_0)->f_3c)(entry);
  entry = GT_LOAD_P(GenObj_26_c_00281fbc_ptr, object4->f_0);
  word = value->f_14;
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ad81c);
  }
  result = GT_LOAD_FN(GenVfn_00281fbc_1, GT_LOAD_P(GenVt_00281fbc_ptr, entry->f_0)->f_3c)(entry);
  result = gt_srem(word, result);
  gen_callee_00281b1c(frame.f_30, result);
  if (((void *) object2) != frame.f_30)
  {
    gen_callee_00257ad8(object2, frame.f_30[0]);
  }
  return gen_callee2_002579ec(frame.f_30);
}
