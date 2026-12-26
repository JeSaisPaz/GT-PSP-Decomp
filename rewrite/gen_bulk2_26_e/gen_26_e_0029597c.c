/* GT PSP EBOOT 0x0029597c - leaf helper */
#include "gen_bulk2_26_e.h"

GenObj_26_e_arg2_1fc3eb *gen_26_e_0029597c(GenObj_26_e_arg2_1fc3eb *object, GenObj_26_e_arg1_734b25 *object2, GenObj_26_e_arg2_1fc3eb *object3)
{
  GenFrame_0029597c frame;
  u32 result;
  s32 state;
  GenObj_26_e_0029597c_ptr *entry;
  GenFp_0029597c_ptr2 word;
  entry = GT_LOAD_P(GenObj_26_e_0029597c_ptr, object3->f_0);
  word = GT_LOAD_FN(GenFp_0029597c_ptr2, GT_LOAD_P(GenVt_0029597c_object2, object2->f_0)->f_84);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ae328);
  }
  result = GT_LOAD_FN(GenVfn_0029597c_1, GT_LOAD_P(GenVt_0029597c_ptr, entry->f_0)->f_4c)(entry);
  (*word)(object, object2, result);
  entry = GT_LOAD_P(GenObj_26_e_0029597c_ptr, object->f_0);
  if ((entry != 0) && ((state = GT_LOAD_FN(GenVfn_0029597c_2, GT_LOAD_P(GenVt_0029597c_ptr, entry->f_0)->f_28)(entry), state != 0)))
  {
    entry = GT_LOAD_P(GenObj_26_e_0029597c_ptr, object->f_0);
    if (entry == 0)
    {
      gen_callee_00257b7c(gen_str_004ae328);
    }
    GT_LOAD_FN(GenVfn_0029597c_3, GT_LOAD_P(GenVt_0029597c_ptr, entry->f_0)->f_60)(frame.f_30, entry);
    if (((void *) object) != frame.f_30)
    {
      gen_callee_00257ad8(object, frame.f_30[0]);
    }
    gen_callee2_002579ec(frame.f_30);
  }
  return object;
}
