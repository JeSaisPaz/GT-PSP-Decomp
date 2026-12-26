/* GT PSP EBOOT 0x0028122c - leaf helper */
#include "gen_bulk2_26_c.h"

u32 gen_26_c_0028122c(GenObj_26_c_arg0_861f6a *object)
{
  GenObj_26_c_0028122c_ptr *entry;
  entry = GT_LOAD_P(GenObj_26_c_0028122c_ptr, object->f_14);
  GT_STORE_P(object->f_0 , gen_tbl_004baa58);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_0028122c_1, GT_LOAD_P(GenVt_0028122c_ptr, entry->f_0)->f_4)(entry);
  }
  return gen_callee_002740b0(object);
}
