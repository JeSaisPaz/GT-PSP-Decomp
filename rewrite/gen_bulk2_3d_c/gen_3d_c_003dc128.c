/* GT PSP EBOOT 0x003dc128 - leaf helper */
#include "gen_bulk2_3d_c.h"

void gen_3d_c_003dc128(GenObj_3d_c_arg0_de9c76 *object)
{
  s32 offset;
  GenObj_3d_c_003dc128_ptr *entry;
  GT_STORE_P(object->f_0 , gen_tbl_004c2838);
  gen_callee_00324dc4(((void *) object) + 0x18);
  entry = GT_LOAD_P(GenObj_3d_c_003dc128_ptr, object->f_10);
  if (entry != 0)
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset != 1)
    {
      entry = GT_LOAD_P(GenObj_3d_c_003dc128_ptr, object->f_8);
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_003dc128_1, GT_LOAD_P(GenVt_003dc128_ptr, entry->f_0)->f_8)(entry);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset != 1)
    {
      entry = GT_LOAD_P(GenObj_3d_c_003dc128_ptr, object->f_8);
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_003dc128_1, GT_LOAD_P(GenVt_003dc128_ptr, entry->f_0)->f_c)(entry);
  }
  entry = GT_LOAD_P(GenObj_3d_c_003dc128_ptr, object->f_8);
  label_1:
  if ((entry != 0) && ((offset = entry->f_4, entry->f_4 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(GenVfn_003dc128_1, GT_LOAD_P(GenVt_003dc128_ptr, entry->f_0)->f_8)(entry);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_003dc128_1, GT_LOAD_P(GenVt_003dc128_ptr, entry->f_0)->f_c)(entry);
    }
  }

  gen_callee3_00360654(object);
  return;
}
