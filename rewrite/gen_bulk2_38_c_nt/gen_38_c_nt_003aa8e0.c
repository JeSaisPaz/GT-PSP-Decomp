/* GT PSP EBOOT 0x003aa8e0 - leaf helper */
#include "gen_bulk2_38_c_nt.h"

void gen_38_c_nt_003aa8e0(u32 value, GenObj_38_c_nt_arg1_d1a61d *value2, u32 value3, float fvalue4)
{
  s32 offset;
  GenObj_38_c_nt_003aa8e0_ptr *entry;
  (void) value;
  if (value2 == 0)
  {
    return;
  }
  entry = GT_LOAD_P(GenObj_38_c_nt_003aa8e0_ptr, value2->f_58);
  if (entry == 0)
  {
    label_1:
    entry = GT_LOAD_P(GenObj_38_c_nt_003aa8e0_ptr, value2->f_50);

  }
  else
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_003aa8e0_1, GT_LOAD_P(GenVt_003aa8e0_ptr, entry->f_0)->f_8)(entry, value2, gt_ptr_from_u32(value3), fvalue4);
      offset = entry->f_8;
      entry->f_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(GenVfn_003aa8e0_1, GT_LOAD_P(GenVt_003aa8e0_ptr, entry->f_0)->f_c)(entry, 0, 0, 0.0f);
        goto label_1;
      }
      entry = GT_LOAD_P(GenObj_38_c_nt_003aa8e0_ptr, value2->f_50);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_38_c_nt_003aa8e0_ptr, value2->f_50);
    }
  }
  if ((entry != 0) && ((offset = entry->f_4, entry->f_4 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(GenVfn_003aa8e0_1, GT_LOAD_P(GenVt_003aa8e0_ptr, entry->f_0)->f_8)(entry, 0, 0, 0.0f);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_003aa8e0_1, GT_LOAD_P(GenVt_003aa8e0_ptr, entry->f_0)->f_c)(entry, 0, 0, 0.0f);
    }
  }
  gen_callee_00324dc4(((void *) value2) + 0x20);
  entry = GT_LOAD_P(GenObj_38_c_nt_003aa8e0_ptr, value2->f_1c);
  if (entry == 0)
  {
    label_2:
    entry = GT_LOAD_P(GenObj_38_c_nt_003aa8e0_ptr, value2->f_14);

  }
  else
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_003aa8e0_1, GT_LOAD_P(GenVt_003aa8e0_ptr, entry->f_0)->f_8)(entry, 0, 0, 0.0f);
      offset = entry->f_8;
      entry->f_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(GenVfn_003aa8e0_1, GT_LOAD_P(GenVt_003aa8e0_ptr, entry->f_0)->f_c)(entry, 0, 0, 0.0f);
        goto label_2;
      }
      entry = GT_LOAD_P(GenObj_38_c_nt_003aa8e0_ptr, value2->f_14);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_38_c_nt_003aa8e0_ptr, value2->f_14);
    }
  }
  if (entry == 0)
  {
    label_3:
    entry = GT_LOAD_P(GenObj_38_c_nt_003aa8e0_ptr, value2->f_c);

  }
  else
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_003aa8e0_1, GT_LOAD_P(GenVt_003aa8e0_ptr, entry->f_0)->f_8)(entry, 0, 0, 0.0f);
      offset = entry->f_8;
      entry->f_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(GenVfn_003aa8e0_1, GT_LOAD_P(GenVt_003aa8e0_ptr, entry->f_0)->f_c)(entry, 0, 0, 0.0f);
        goto label_3;
      }
      entry = GT_LOAD_P(GenObj_38_c_nt_003aa8e0_ptr, value2->f_c);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_38_c_nt_003aa8e0_ptr, value2->f_c);
    }
  }
  if (entry != 0)
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset != 1)
    {
      entry = GT_LOAD_P(GenObj_38_c_nt_003aa8e0_ptr, value2->f_4);
      goto label_4;
    }
    GT_LOAD_FN(GenVfn_003aa8e0_1, GT_LOAD_P(GenVt_003aa8e0_ptr, entry->f_0)->f_8)(entry, 0, 0, 0.0f);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset != 1)
    {
      entry = GT_LOAD_P(GenObj_38_c_nt_003aa8e0_ptr, value2->f_4);
      goto label_4;
    }
    GT_LOAD_FN(GenVfn_003aa8e0_1, GT_LOAD_P(GenVt_003aa8e0_ptr, entry->f_0)->f_c)(entry, 0, 0, 0.0f);
  }
  entry = GT_LOAD_P(GenObj_38_c_nt_003aa8e0_ptr, value2->f_4);
  label_4:
  if ((entry != 0) && ((offset = entry->f_4, entry->f_4 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(GenVfn_003aa8e0_1, GT_LOAD_P(GenVt_003aa8e0_ptr, entry->f_0)->f_8)(entry, 0, 0, 0.0f);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_003aa8e0_1, GT_LOAD_P(GenVt_003aa8e0_ptr, entry->f_0)->f_c)(entry, 0, 0, 0.0f);
    }
  }

  gen_callee_00360654(value2);
  return;
}
