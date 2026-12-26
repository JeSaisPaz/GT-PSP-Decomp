/* GT PSP EBOOT 0x0026ff04 - leaf helper */
#include "gen_bulk2_26_b.h"

u32 gen_26_b_0026ff04(GenObj_26_b_arg0_20cc72 *value, u8 *object2, u32 value3, GenObj_26_b_arg3_01a0ac *object4)
{
  GenFrame_0026ff04 frame;
  s16 word;
  u32 result;
  GenObj_26_b_0026ff04_ptr *entry;
  (void) value3;
  entry = GT_LOAD_P(GenObj_26_b_0026ff04_ptr, object4->f_0);
  word = value->f_14;
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004acba8);
  }
  result = GT_LOAD_FN(GenVfn_0026ff04_1, GT_LOAD_P(GenVt_0026ff04_ptr, entry->f_0)->f_4c)(entry);
  gen_callee_00281b1c(frame.f_20, ((s32) word) | result);
  if (((void *) object2) != frame.f_20)
  {
    gen_callee_00257ad8(object2, frame.f_20[0]);
  }
  return gen_callee_002579ec(frame.f_20);
}
