/* GT PSP EBOOT 0x003ac17c - leaf helper */
#include "gen_bulk2_38_d.h"

void gen_38_d_003ac17c(GenObj_38_d_arg0_59bf21 *object, u32 value2, u32 value3)
{
  s32 offset;
  GenObj_38_d_003ac17c_ptr *entry;
  entry = GT_LOAD_P(GenObj_38_d_003ac17c_ptr, object->f_28);
  GT_STORE_P(object->f_0 , gen_tbl_004bef78);
  if (entry == 0)
  {
    label_1:
    entry = GT_LOAD_P(GenObj_38_d_003ac17c_ptr, object->f_20);

  }
  else
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_003ac17c_1, GT_LOAD_P(GenVt_003ac17c_ptr, entry->f_0)->f_8)(entry, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3));
      offset = entry->f_8;
      entry->f_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(GenVfn_003ac17c_1, GT_LOAD_P(GenVt_003ac17c_ptr, entry->f_0)->f_c)(entry, 0, 0);
        goto label_1;
      }
      entry = GT_LOAD_P(GenObj_38_d_003ac17c_ptr, object->f_20);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_38_d_003ac17c_ptr, object->f_20);
    }
  }
  if (entry == 0)
  {
    label_2:
    entry = GT_LOAD_P(GenObj_38_d_003ac17c_ptr, object->f_14);

  }
  else
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_003ac17c_1, GT_LOAD_P(GenVt_003ac17c_ptr, entry->f_0)->f_8)(entry, 0, 0);
      offset = entry->f_8;
      entry->f_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(GenVfn_003ac17c_1, GT_LOAD_P(GenVt_003ac17c_ptr, entry->f_0)->f_c)(entry, 0, 0);
        goto label_2;
      }
      entry = GT_LOAD_P(GenObj_38_d_003ac17c_ptr, object->f_14);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_38_d_003ac17c_ptr, object->f_14);
    }
  }
  if (entry != 0)
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset != 1)
    {
      entry = GT_LOAD_P(GenObj_38_d_003ac17c_ptr, object->f_c);
      goto label_3;
    }
    GT_LOAD_FN(GenVfn_003ac17c_1, GT_LOAD_P(GenVt_003ac17c_ptr, entry->f_0)->f_8)(entry, 0, 0);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset != 1)
    {
      entry = GT_LOAD_P(GenObj_38_d_003ac17c_ptr, object->f_c);
      goto label_3;
    }
    GT_LOAD_FN(GenVfn_003ac17c_1, GT_LOAD_P(GenVt_003ac17c_ptr, entry->f_0)->f_c)(entry, 0, 0);
  }
  entry = GT_LOAD_P(GenObj_38_d_003ac17c_ptr, object->f_c);
  label_3:
  if ((entry != 0) && ((offset = entry->f_4, entry->f_4 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(GenVfn_003ac17c_1, GT_LOAD_P(GenVt_003ac17c_ptr, entry->f_0)->f_8)(entry, 0, 0);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_003ac17c_1, GT_LOAD_P(GenVt_003ac17c_ptr, entry->f_0)->f_c)(entry, 0, 0);
    }
  }

  gen_callee_00360654(object);
  return;
}
