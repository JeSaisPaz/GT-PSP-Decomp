/* GT PSP EBOOT 0x002cf638 - leaf helper */
#include "gen_bulk2_2c_a.h"

void gen_2c_a_002cf638(GenObj_2c_a_arg0_0d97eb *value)
{
  GenObj_2c_a_002cf638_ptr *entry;
  entry = (void *) GT_LOAD_P(void, value->f_1c_ptr);
  value->f_18 = 0;
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_002cf638_1, GT_LOAD_P(GenVt_002cf638_ptr, entry->f_0)->f_4)(entry);
  }
  value->f_1c = 0;
  if (value->f_20 != 0)
  {
    gen_callee_00360654(value->f_20);
  }
  value->f_20_u32 = 0;
  if (value->f_24 != 0)
  {
    gen_callee_00360654(value->f_24);
  }
  value->f_24_u32 = 0;
  return;
}
