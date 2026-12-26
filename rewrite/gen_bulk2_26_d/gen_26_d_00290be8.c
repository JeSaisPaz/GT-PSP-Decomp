/* GT PSP EBOOT 0x00290be8 - leaf helper */
#include "gen_bulk2_26_d.h"

void gen_26_d_00290be8(GenObj_26_d_arg0_4d9e03 *value, GenObj_26_d_arg1_aa173a *object2)
{
  s32 state;
  void *handle;
  GenObj_26_d_00290be8_ptr *entry;
  entry = GT_LOAD_P(GenObj_26_d_00290be8_ptr, object2->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ae11c);
  }
  state = GT_LOAD_FN(GenVfn_00290be8_1, GT_LOAD_P(GenVt_00290be8_ptr, entry->f_0)->f_d8)(entry);
  entry = GT_LOAD_P(GenObj_26_d_00290be8_ptr, object2->f_0);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ae11c);
  }
  handle = GT_LOAD_FN(GenVfn_00290be8_2, GT_LOAD_P(GenVt_00290be8_ptr, entry->f_0)->f_dc)(entry, 0);
  gen_callee_002908a8(value, state);
  if ((handle == 0) || (state == 0))
  {
    return;
  }
  gen_callee2_00375a88(GT_LOAD_P(void, value->f_14), handle, state);
  return;
}
