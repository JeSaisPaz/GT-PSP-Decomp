/* GT PSP EBOOT 0x00274f54 - leaf helper */
#include "gen_bulk2_26_b.h"

u32 gen_26_b_00274f54(u8 *object, GenObj_26_b_arg1_8f9c16 *object2)
{
  GenFrame_00274f54 frame;
  GenObj_26_b_00274f54_ptr *entry;
  entry = GT_LOAD_P(GenObj_26_b_00274f54_ptr, object2->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ace38);
  }
  gen_callee_0027f160(frame.f_20, GT_LOAD_FN(GenVfn_00274f54_1, GT_LOAD_P(GenVt_00274f54_ptr, entry->f_0)->f_40)(entry));
  if (((void *) object) != frame.f_20)
  {
    gen_callee_00257ad8(object, frame.f_20[0]);
  }
  return gen_callee_002579ec(frame.f_20);
}
