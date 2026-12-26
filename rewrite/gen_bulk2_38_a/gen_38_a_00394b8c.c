/* GT PSP EBOOT 0x00394b8c - leaf helper */
#include "gen_bulk2_38_a.h"

void gen_38_a_00394b8c(GenObj_38_a_arg0_1cf319 *object)
{
  s32 offset;
  GenObj_38_a_00394b8c_ptr *entry;
  GT_STORE_P(object->f_0 , gen_tbl_004bbbc8);
  if (object->f_8 != 0)
  {
    gen_callee_002f35a0(gt_ptr_from_u32(*((u32 *) (((void *) object) + 8))));
  }
  entry = GT_LOAD_P(GenObj_38_a_00394b8c_ptr, object->f_28);
  GT_STORE_P(object->f_0 , gen_tbl_004bef78);
  if (entry == 0)
  {
    label_1:
    entry = GT_LOAD_P(GenObj_38_a_00394b8c_ptr, object->f_20);

  }
  else
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_00394b8c_1, GT_LOAD_P(GenVt_00394b8c_ptr, entry->f_0)->f_8)(entry);
      offset = entry->f_8;
      entry->f_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(GenVfn_00394b8c_1, GT_LOAD_P(GenVt_00394b8c_ptr, entry->f_0)->f_c)(entry);
        goto label_1;
      }
      entry = GT_LOAD_P(GenObj_38_a_00394b8c_ptr, object->f_20);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_38_a_00394b8c_ptr, object->f_20);
    }
  }
  if (entry == 0)
  {
    label_2:
    entry = GT_LOAD_P(GenObj_38_a_00394b8c_ptr, object->f_14);

  }
  else
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_00394b8c_1, GT_LOAD_P(GenVt_00394b8c_ptr, entry->f_0)->f_8)(entry);
      offset = entry->f_8;
      entry->f_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(GenVfn_00394b8c_1, GT_LOAD_P(GenVt_00394b8c_ptr, entry->f_0)->f_c)(entry);
        goto label_2;
      }
      entry = GT_LOAD_P(GenObj_38_a_00394b8c_ptr, object->f_14);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_38_a_00394b8c_ptr, object->f_14);
    }
  }
  if (entry != 0)
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset != 1)
    {
      entry = GT_LOAD_P(GenObj_38_a_00394b8c_ptr, object->f_c);
      goto label_3;
    }
    GT_LOAD_FN(GenVfn_00394b8c_1, GT_LOAD_P(GenVt_00394b8c_ptr, entry->f_0)->f_8)(entry);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset != 1)
    {
      entry = GT_LOAD_P(GenObj_38_a_00394b8c_ptr, object->f_c);
      goto label_3;
    }
    GT_LOAD_FN(GenVfn_00394b8c_1, GT_LOAD_P(GenVt_00394b8c_ptr, entry->f_0)->f_c)(entry);
  }
  entry = GT_LOAD_P(GenObj_38_a_00394b8c_ptr, object->f_c);
  label_3:
  if ((entry != 0) && ((offset = entry->f_4, entry->f_4 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(GenVfn_00394b8c_1, GT_LOAD_P(GenVt_00394b8c_ptr, entry->f_0)->f_8)(entry);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_00394b8c_1, GT_LOAD_P(GenVt_00394b8c_ptr, entry->f_0)->f_c)(entry);
      return;
    }
  }

  return;
}
