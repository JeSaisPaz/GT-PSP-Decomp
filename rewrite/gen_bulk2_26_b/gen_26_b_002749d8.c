/* GT PSP EBOOT 0x002749d8 - leaf helper */
#include "gen_bulk2_26_b.h"

u32 gen_26_b_002749d8(u8 *object, GenObj_26_b_arg1_b8b1ae *object2)
{
  GenFrame_002749d8 frame;
  u32 result;
  GenObj_26_b_002749d8_ptr *entry;
  entry = GT_LOAD_P(GenObj_26_b_002749d8_ptr, object2->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ace38);
  }
  result = GT_LOAD_FN(GenVfn_002749d8_1, GT_LOAD_P(GenVt_002749d8_ptr, entry->f_0)->f_14)(entry);
  gen_callee_00281b1c(frame.f_20, result);
  if (((void *) object) != frame.f_20)
  {
    gen_callee_00257ad8(object, frame.f_20[0]);
  }
  return gen_callee_002579ec(frame.f_20);
}
