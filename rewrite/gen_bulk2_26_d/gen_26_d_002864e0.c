/* GT PSP EBOOT 0x002864e0 - leaf helper */
#include "gen_bulk2_26_d.h"

u32 gen_26_d_002864e0(GenObj_26_d_arg0_701178 *value, u32 value2)
{
  GenObj_26_d_002864e0_ptr *entry;
  entry = GT_LOAD_P(GenObj_26_d_002864e0_ptr, value->f_18);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004adb8c);
  }
  return GT_LOAD_FN(GenVfn_002864e0_1, GT_LOAD_P(GenVt_002864e0_ptr, entry->f_0)->f_74)(entry, ((void *) value) + 0x1c, value2);
}
