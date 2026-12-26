/* GT PSP EBOOT 0x00282848 - leaf helper */
#include "gen_bulk2_26_d.h"

u32 gen_26_d_00282848(GenObj_26_d_arg0_5c4f79 *value, u8 *object2, u32 value3, GenObj_26_d_arg3_ba6ecb *object4)
{
  GenFrame_00282848 frame;
  u32 result;
  GenObj_26_d_00282848_ptr *entry;
  s32 word;
  (void) value3;
  entry = GT_LOAD_P(GenObj_26_d_00282848_ptr, object4->f_0);
  word = value->f_14;
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ad81c);
  }
  result = GT_LOAD_FN(GenVfn_00282848_1, GT_LOAD_P(GenVt_00282848_ptr, entry->f_0)->f_4c)(entry);
  gen_callee_00281b1c(frame.f_20, word >> (result & 0x1f));
  if (((void *) object2) != frame.f_20)
  {
    gen_callee_00257ad8(object2, frame.f_20[0]);
  }
  return gen_callee_002579ec(frame.f_20);
}
