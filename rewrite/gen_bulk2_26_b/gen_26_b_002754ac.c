/* GT PSP EBOOT 0x002754ac - leaf helper */
#include "gen_bulk2_26_b.h"

void gen_26_b_002754ac(u8 *object, GenObj_26_b_arg1_bb85ca *object2, s32 value3)
{
  GenFrame_002754ac frame;
  GenObj_26_b_002754ac_ptr *entry;
  if (value3 == 0)
  {
    entry = GT_LOAD_P(GenObj_26_b_002754ac_ptr, object2->f_0);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_004ace38);
    }
    GT_LOAD_FN(GenVfn_002754ac_1, GT_LOAD_P(GenVt_002754ac_ptr, entry->f_0)->f_b8)(frame.f_20, entry);
    if (((void *) object) != frame.f_20)
    {
      gen_callee_00257ad8(object, frame.f_20[0]);
    }
    gen_callee_002579ec(frame.f_20);
  }
  return;
}
