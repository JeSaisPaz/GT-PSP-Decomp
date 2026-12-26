/* GT PSP EBOOT 0x0029231c - leaf helper */
#include "gen_bulk2_26_e.h"

u32 gen_26_e_0029231c(GenObj_26_e_arg0_b39130 *value, u8 *object2, u32 value3, GenObj_26_e_arg3_65a0f0 *object4)
{
  GenFrame_0029231c frame;
  s8 offset;
  s32 offset2;
  GenObj_26_e_0029231c_ptr *entry;
  (void) value3;
  entry = GT_LOAD_P(GenObj_26_e_0029231c_ptr, object4->f_0);
  offset = value->f_14;
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ae1e8);
  }
  offset2 = GT_LOAD_FN(GenVfn_0029231c_1, GT_LOAD_P(GenVt_0029231c_ptr, entry->f_0)->f_34)(entry);
  gen_callee_00281b1c(frame.f_20, offset + offset2);
  if (((void *) object2) != frame.f_20)
  {
    gen_callee_00257ad8(object2, frame.f_20[0]);
  }
  return gen_callee_002579ec(frame.f_20);
}
