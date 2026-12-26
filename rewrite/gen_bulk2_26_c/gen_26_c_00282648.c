/* GT PSP EBOOT 0x00282648 - leaf helper */
#include "gen_bulk2_26_c.h"

u32 gen_26_c_00282648(GenObj_26_c_arg0_4a082b *value, u8 *object2, u32 value3, GenObj_26_c_arg3_1ede43 *object4)
{
  GenFrame_00282648 frame;
  u32 result;
  GenObj_26_c_00282648_ptr *entry;
  u32 word;
  (void) value3;
  entry = GT_LOAD_P(GenObj_26_c_00282648_ptr, object4->f_0);
  word = value->f_14;
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ad81c);
  }
  result = GT_LOAD_FN(GenVfn_00282648_1, GT_LOAD_P(GenVt_00282648_ptr, entry->f_0)->f_4c)(entry);
  gen_callee_00281b1c(frame.f_20, word & result);
  if (((void *) object2) != frame.f_20)
  {
    gen_callee_00257ad8(object2, frame.f_20[0]);
  }
  return gen_callee2_002579ec(frame.f_20);
}
