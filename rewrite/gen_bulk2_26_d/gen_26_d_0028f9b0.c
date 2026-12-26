/* GT PSP EBOOT 0x0028f9b0 - leaf helper */
#include "gen_bulk2_26_d.h"

u32 gen_26_d_0028f9b0(GenObj_26_d_arg0_32251b *value)
{
  GenObj_26_d_0028f9b0_ptr *entry;
  entry = GT_LOAD_P(GenObj_26_d_0028f9b0_ptr, value->f_1c);
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004ae08c);
  }
  return GT_LOAD_FN(GenVfn_0028f9b0_1, GT_LOAD_P(GenVt_0028f9b0_ptr, entry->f_0)->f_d8)(entry);
}
