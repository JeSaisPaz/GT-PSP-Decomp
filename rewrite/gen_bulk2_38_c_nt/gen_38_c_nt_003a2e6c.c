/* GT PSP EBOOT 0x003a2e6c - leaf helper */
#include "gen_bulk2_38_c_nt.h"

void gen_38_c_nt_003a2e6c(GenObj_38_c_nt_arg0_d2622c *object)
{
  s32 offset;
  GenObj_38_c_nt_003a2e6c_ptr *entry;
  GT_STORE_P(object->f_0 , gen_tbl_004bd768);
  if (object->f_8 != 0)
  {
    gen_callee_002f4ab0(object->f_8, 0);
  }
  entry = GT_LOAD_P(GenObj_38_c_nt_003a2e6c_ptr, object->f_28);
  GT_STORE_P(object->f_0 , gen_tbl_004bef78);
  if (entry == 0)
  {
    label_1:
    entry = GT_LOAD_P(GenObj_38_c_nt_003a2e6c_ptr, object->f_20);

  }
  else
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_003a2e6c_1, GT_LOAD_P(GenVt_003a2e6c_ptr, entry->f_0)->f_8)(entry);
      offset = entry->f_8;
      entry->f_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(GenVfn_003a2e6c_1, GT_LOAD_P(GenVt_003a2e6c_ptr, entry->f_0)->f_c)(entry);
        goto label_1;
      }
      entry = GT_LOAD_P(GenObj_38_c_nt_003a2e6c_ptr, object->f_20);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_38_c_nt_003a2e6c_ptr, object->f_20);
    }
  }
  if (entry == 0)
  {
    label_2:
    entry = GT_LOAD_P(GenObj_38_c_nt_003a2e6c_ptr, object->f_14);

  }
  else
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_003a2e6c_1, GT_LOAD_P(GenVt_003a2e6c_ptr, entry->f_0)->f_8)(entry);
      offset = entry->f_8;
      entry->f_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(GenVfn_003a2e6c_1, GT_LOAD_P(GenVt_003a2e6c_ptr, entry->f_0)->f_c)(entry);
        goto label_2;
      }
      entry = GT_LOAD_P(GenObj_38_c_nt_003a2e6c_ptr, object->f_14);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_38_c_nt_003a2e6c_ptr, object->f_14);
    }
  }
  if (entry != 0)
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset != 1)
    {
      entry = GT_LOAD_P(GenObj_38_c_nt_003a2e6c_ptr, object->f_c);
      goto label_3;
    }
    GT_LOAD_FN(GenVfn_003a2e6c_1, GT_LOAD_P(GenVt_003a2e6c_ptr, entry->f_0)->f_8)(entry);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset != 1)
    {
      entry = GT_LOAD_P(GenObj_38_c_nt_003a2e6c_ptr, object->f_c);
      goto label_3;
    }
    GT_LOAD_FN(GenVfn_003a2e6c_1, GT_LOAD_P(GenVt_003a2e6c_ptr, entry->f_0)->f_c)(entry);
  }
  entry = GT_LOAD_P(GenObj_38_c_nt_003a2e6c_ptr, object->f_c);
  label_3:
  if ((entry != 0) && ((offset = entry->f_4, entry->f_4 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(GenVfn_003a2e6c_1, GT_LOAD_P(GenVt_003a2e6c_ptr, entry->f_0)->f_8)(entry);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_003a2e6c_1, GT_LOAD_P(GenVt_003a2e6c_ptr, entry->f_0)->f_c)(entry);
    }
  }

  gen_callee_00360654(object);
  return;
}
