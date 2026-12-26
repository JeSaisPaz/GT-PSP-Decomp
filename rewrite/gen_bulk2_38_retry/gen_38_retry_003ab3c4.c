/* GT PSP EBOOT 0x003ab3c4 - leaf helper */
#include "gen_bulk2_38_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_38_retry_003ab3c4(GenObj_38_retry_arg0_db5a61 *object, u32 value2, u32 value3)
{
  s32 offset;
  GenObj_38_retry_003ab3c4_ptr *entry;
  entry = GT_LOAD_P(GenObj_38_retry_003ab3c4_ptr, object->f_2c);
  GT_STORE_P(object->f_0 , gen_tbl_004befe0);
  if (entry != 0)
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset != 1)
    {
      entry = GT_LOAD_P(GenObj_38_retry_003ab3c4_ptr, object->f_24);
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_003ab3c4_1, GT_LOAD_P(GenVt_003ab3c4_ptr, entry->f_0)->f_8)(entry, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3));
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset != 1)
    {
      entry = GT_LOAD_P(GenObj_38_retry_003ab3c4_ptr, object->f_24);
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_003ab3c4_1, GT_LOAD_P(GenVt_003ab3c4_ptr, entry->f_0)->f_c)(entry, 0, 0);
  }
  entry = GT_LOAD_P(GenObj_38_retry_003ab3c4_ptr, object->f_24);
  label_1:
  if ((entry != 0) && ((offset = entry->f_8, entry->f_8 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(GenVfn_003ab3c4_1, GT_LOAD_P(GenVt_003ab3c4_ptr, entry->f_0)->f_c)(entry, 0, 0);
  }

  GT_STORE_P(object->f_0 , gen_tbl_004bf000);
  gen_callee_b738e8_00360654(object);
  return;
}
