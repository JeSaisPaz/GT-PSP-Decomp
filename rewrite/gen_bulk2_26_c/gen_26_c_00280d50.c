/* GT PSP EBOOT 0x00280d50 - leaf helper */
#include "gen_bulk2_26_c.h"

void gen_26_c_00280d50(GenObj_26_c_arg0_78b684 *value)
{
  GenObj_26_c_00280d50_ptr *entry;
  gen_callee_00273ff8(value);
  entry = (void *) GT_LOAD_P(void, value->f_14_ptr);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_00280d50_1, GT_LOAD_P(GenVt_00280d50_ptr, entry->f_0)->f_4)(entry);
  }
  value->f_14 = 0;
  return;
}
