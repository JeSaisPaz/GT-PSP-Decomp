/* GT PSP EBOOT 0x003dc238 - leaf helper */
#include "gen_bulk2_3d_c.h"

void gen_3d_c_003dc238(GenObj_3d_c_arg0_0d5e2d *object, u32 value2, u32 value3)
{
  s32 offset;
  GenObj_3d_c_003dc238_ptr *entry;
  entry = GT_LOAD_P(GenObj_3d_c_003dc238_ptr, object->f_44);
  GT_STORE_P(object->f_0 , gen_tbl_004c2850);
  if ((entry != 0) && ((offset = entry->f_4, entry->f_4 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(GenVfn_003dc238_1, GT_LOAD_P(GenVt_003dc238_ptr, entry->f_0)->f_8)(entry, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3));
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_003dc238_1, GT_LOAD_P(GenVt_003dc238_ptr, entry->f_0)->f_c)(entry, 0, 0);
    }
  }
  GT_STORE_P(object->f_0 , gen_tbl_004c2838);
  gen_callee_00324dc4(((void *) object) + 0x18);
  entry = GT_LOAD_P(GenObj_3d_c_003dc238_ptr, object->f_10);
  if (entry != 0)
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset != 1)
    {
      entry = GT_LOAD_P(GenObj_3d_c_003dc238_ptr, object->f_8);
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_003dc238_1, GT_LOAD_P(GenVt_003dc238_ptr, entry->f_0)->f_8)(entry, 0, 0);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset != 1)
    {
      entry = GT_LOAD_P(GenObj_3d_c_003dc238_ptr, object->f_8);
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_003dc238_1, GT_LOAD_P(GenVt_003dc238_ptr, entry->f_0)->f_c)(entry, 0, 0);
  }
  entry = GT_LOAD_P(GenObj_3d_c_003dc238_ptr, object->f_8);
  label_1:
  if ((entry != 0) && ((offset = entry->f_4, entry->f_4 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(GenVfn_003dc238_1, GT_LOAD_P(GenVt_003dc238_ptr, entry->f_0)->f_8)(entry, 0, 0);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_003dc238_1, GT_LOAD_P(GenVt_003dc238_ptr, entry->f_0)->f_c)(entry, 0, 0);
    }
  }

  gen_callee3_00360654(object);
  return;
}
