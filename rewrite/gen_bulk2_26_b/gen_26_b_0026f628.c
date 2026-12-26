/* GT PSP EBOOT 0x0026f628 - leaf helper */
#include "gen_bulk2_26_b.h"

u32 gen_26_b_0026f628(GenObj_26_b_arg0_20cc72 *value, u8 *object2, u32 value3, GenObj_26_b_arg3_edee18 *object4)
{
  GenFrame_0026f628 frame;
  s16 offset;
  s32 offset2;
  GenObj_26_b_0026f628_ptr *entry;
  (void) value3;
  entry = GT_LOAD_P(GenObj_26_b_0026f628_ptr, object4->f_0);
  offset = value->f_14;
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004acba8);
  }
  offset2 = GT_LOAD_FN(GenVfn_0026f628_1, GT_LOAD_P(GenVt_0026f628_ptr, entry->f_0)->f_38)(entry);
  gen_callee_00281b1c(frame.f_20, offset - offset2);
  if (((void *) object2) != frame.f_20)
  {
    gen_callee_00257ad8(object2, frame.f_20[0]);
  }
  return gen_callee_002579ec(frame.f_20);
}
