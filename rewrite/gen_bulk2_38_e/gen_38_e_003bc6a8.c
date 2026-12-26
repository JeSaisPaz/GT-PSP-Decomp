/* GT PSP EBOOT 0x003bc6a8 - leaf helper */
#include "gen_bulk2_38_e.h"

void gen_38_e_003bc6a8(GenObj_38_e_arg0_4d6ad6 *object, u32 value2, u32 value3, float fvalue4)
{
  s32 offset;
  GenObj_38_e_003bc6a8_ptr *entry;
  entry = GT_LOAD_P(GenObj_38_e_003bc6a8_ptr, object->f_8);
  GT_STORE_P(object->f_0 , gen_tbl_004c0388);
  if ((entry != 0) && ((offset = entry->f_4, entry->f_4 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(GenVfn_003bc6a8_1, GT_LOAD_P(GenVt_003bc6a8_ptr, entry->f_0)->f_8)(entry, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), fvalue4);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_003bc6a8_1, GT_LOAD_P(GenVt_003bc6a8_ptr, entry->f_0)->f_c)(entry, 0, 0, 0.0f);
    }
  }
  GT_STORE_P(object->f_0 , gen_tbl_004be548);
  return;
}
