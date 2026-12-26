/* GT PSP EBOOT 0x000ad938 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000ad938_op(GenObj_rem_arg0_e058fc *object, u32 value2, u32 value3)
{
  GenObj_rem_000ad938_ptr *entry;
  entry = (void *) GT_LOAD_P(void, object->f_4_ptr);
  GT_STORE_P(object->f_0 , gen_tbl_004bf0d0);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_000ad938_1, GT_LOAD_P(GenVt_000ad938_ptr, entry->f_0)->f_4)(entry, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3));
  }
  object->f_4 = 0;
  GT_STORE_P(object->f_0 , gen_tbl_004bf138);
  gen_callee_00360654(object);
  return;
}
