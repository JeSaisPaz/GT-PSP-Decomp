/* GT PSP EBOOT 0x00275420 - leaf helper */
#include "gen_bulk2_26_b.h"

u32 gen_26_b_00275420(u8 *object, GenObj_26_b_arg1_d34fd5 *object2, u32 value3, u32 value4)
{
  GenFrame_00275420 frame;
  GenObj_26_b_00275420_ptr *entry;
  entry = GT_LOAD_P(GenObj_26_b_00275420_ptr, object2->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ace38);
  }
  GT_LOAD_FN(GenVfn_00275420_1, GT_LOAD_P(GenVt_00275420_ptr, entry->f_0)->f_b0)(frame.f_30, entry, value3, value4);
  if (((void *) object) != frame.f_30)
  {
    gen_callee_00257ad8(object, frame.f_30[0]);
  }
  return gen_callee_002579ec(frame.f_30);
}
