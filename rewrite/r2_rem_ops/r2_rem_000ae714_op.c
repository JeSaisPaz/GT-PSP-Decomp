/* GT PSP EBOOT 0x000ae714 - leaf helper */
#include "r2_rem_ops.h"

void r2_rem_000ae714_op(GenObj_rem_arg0_711c80 *object, u32 value2, u32 value3, float fvalue4)
{
  GenObj_rem_000ae714_ptr *entry;
  entry = (void *) GT_LOAD_P(void, object->f_4_ptr);
  GT_STORE_P(object->f_0 , gen_tbl_004bf0d0);
  if (entry != 0)
  {
    GT_LOAD_FN(GenVfn_000ae714_1, GT_LOAD_P(GenVt_000ae714_ptr, entry->f_0)->f_4)(entry, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), fvalue4);
  }
  object->f_4 = 0;
  GT_STORE_P(object->f_0 , gen_tbl_004bf138);
  return;
}
