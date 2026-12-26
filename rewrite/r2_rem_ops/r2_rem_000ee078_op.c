/* GT PSP EBOOT 0x000ee078 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000ee078_op(GenObj_rem_arg0_2f06c4 *object)
{
  GenObj_rem_000ee078_ptr *entry;
  GT_STORE_P(object->f_0 , gen_tbl_004bfb48);
  gen_callee_000edc98(object);
  entry = (void *) GT_LOAD_P(void, object->f_c_ptr);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_000ee078_1, GT_LOAD_P(GenVt_000ee078_ptr, entry->f_0)->f_0)(entry, object->f_8);
    object->f_8 = 0;
    object->f_c = 0;
  }
  GT_STORE_P(object->f_0 , gen_tbl_004bb518);
  return;
}
