/* GT PSP EBOOT 0x0031b0a0 - leaf helper */
#include "gen_bulk2_2c_n.h"

void *gen_2c_n_0031b0a0(void)
{
  GenObj_2c_n_0031b0a0_ptr *entry;
  entry = gen_callee_0031b028();
  return GT_LOAD_FN(GenVfn_0031b0a0_1, GT_LOAD_P(GenVt_0031b0a0_ptr, entry->f_0)->f_8)(entry);
}
