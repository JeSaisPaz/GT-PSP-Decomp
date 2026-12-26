/* GT PSP EBOOT 0x0031c168 - leaf helper */
#include "gen_bulk2_2c_n.h"

void *gen_2c_n_0031c168(void)
{
  GenObj_2c_n_0031c168_ptr *entry;
  entry = gen_callee_0031c0f0();
  return GT_LOAD_FN(GenVfn_0031c168_1, GT_LOAD_P(GenVt_0031c168_ptr, entry->f_0)->f_8)(entry);
}
