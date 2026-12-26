/* GT PSP EBOOT 0x003cbac0 - leaf helper */
#include "gen_bulk2_38_f.h"

void gen_38_f_003cbac0(u32 value, GenObj_38_f_arg1_55de99 *value2, u32 value3, float fvalue4)
{
  s32 offset;
  GenObj_38_f_003cbac0_ptr *entry;
  (void) value;
  if (value2 == 0)
  {
    return;
  }
  entry = GT_LOAD_P(GenObj_38_f_003cbac0_ptr, value2->f_40);
  if (entry == 0)
  {
    label_1:
    entry = GT_LOAD_P(GenObj_38_f_003cbac0_ptr, value2->f_38);

  }
  else
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_003cbac0_1, GT_LOAD_P(GenVt_003cbac0_ptr, entry->f_0)->f_8)(entry, value2, gt_ptr_from_u32(value3), fvalue4);
      offset = entry->f_8;
      entry->f_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(GenVfn_003cbac0_1, GT_LOAD_P(GenVt_003cbac0_ptr, entry->f_0)->f_c)(entry, 0, 0, 0.0f);
        goto label_1;
      }
      entry = GT_LOAD_P(GenObj_38_f_003cbac0_ptr, value2->f_38);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_38_f_003cbac0_ptr, value2->f_38);
    }
  }
  if (entry == 0)
  {
    label_2:
    entry = GT_LOAD_P(GenObj_38_f_003cbac0_ptr, value2->f_2c);

  }
  else
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_003cbac0_1, GT_LOAD_P(GenVt_003cbac0_ptr, entry->f_0)->f_8)(entry, 0, 0, 0.0f);
      offset = entry->f_8;
      entry->f_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(GenVfn_003cbac0_1, GT_LOAD_P(GenVt_003cbac0_ptr, entry->f_0)->f_c)(entry, 0, 0, 0.0f);
        goto label_2;
      }
      entry = GT_LOAD_P(GenObj_38_f_003cbac0_ptr, value2->f_2c);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_38_f_003cbac0_ptr, value2->f_2c);
    }
  }
  if (entry == 0)
  {
    label_3:
    entry = GT_LOAD_P(GenObj_38_f_003cbac0_ptr, value2->f_24);

  }
  else
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_003cbac0_1, GT_LOAD_P(GenVt_003cbac0_ptr, entry->f_0)->f_8)(entry, 0, 0, 0.0f);
      offset = entry->f_8;
      entry->f_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(GenVfn_003cbac0_1, GT_LOAD_P(GenVt_003cbac0_ptr, entry->f_0)->f_c)(entry, 0, 0, 0.0f);
        goto label_3;
      }
      entry = GT_LOAD_P(GenObj_38_f_003cbac0_ptr, value2->f_24);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_38_f_003cbac0_ptr, value2->f_24);
    }
  }
  if (entry == 0)
  {
    label_4:
    entry = GT_LOAD_P(GenObj_38_f_003cbac0_ptr, value2->f_1c);

  }
  else
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_003cbac0_1, GT_LOAD_P(GenVt_003cbac0_ptr, entry->f_0)->f_8)(entry, 0, 0, 0.0f);
      offset = entry->f_8;
      entry->f_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(GenVfn_003cbac0_1, GT_LOAD_P(GenVt_003cbac0_ptr, entry->f_0)->f_c)(entry, 0, 0, 0.0f);
        goto label_4;
      }
      entry = GT_LOAD_P(GenObj_38_f_003cbac0_ptr, value2->f_1c);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_38_f_003cbac0_ptr, value2->f_1c);
    }
  }
  if (entry == 0)
  {
    label_5:
    entry = GT_LOAD_P(GenObj_38_f_003cbac0_ptr, value2->f_14);

  }
  else
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_003cbac0_1, GT_LOAD_P(GenVt_003cbac0_ptr, entry->f_0)->f_8)(entry, 0, 0, 0.0f);
      offset = entry->f_8;
      entry->f_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(GenVfn_003cbac0_1, GT_LOAD_P(GenVt_003cbac0_ptr, entry->f_0)->f_c)(entry, 0, 0, 0.0f);
        goto label_5;
      }
      entry = GT_LOAD_P(GenObj_38_f_003cbac0_ptr, value2->f_14);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_38_f_003cbac0_ptr, value2->f_14);
    }
  }
  if (entry != 0)
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset != 1)
    {
      entry = GT_LOAD_P(GenObj_38_f_003cbac0_ptr, value2->f_c);
      goto label_6;
    }
    GT_LOAD_FN(GenVfn_003cbac0_1, GT_LOAD_P(GenVt_003cbac0_ptr, entry->f_0)->f_8)(entry, 0, 0, 0.0f);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset != 1)
    {
      entry = GT_LOAD_P(GenObj_38_f_003cbac0_ptr, value2->f_c);
      goto label_6;
    }
    GT_LOAD_FN(GenVfn_003cbac0_1, GT_LOAD_P(GenVt_003cbac0_ptr, entry->f_0)->f_c)(entry, 0, 0, 0.0f);
  }
  entry = GT_LOAD_P(GenObj_38_f_003cbac0_ptr, value2->f_c);
  label_6:
  if ((entry != 0) && ((offset = entry->f_4, entry->f_4 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(GenVfn_003cbac0_1, GT_LOAD_P(GenVt_003cbac0_ptr, entry->f_0)->f_8)(entry, 0, 0, 0.0f);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_003cbac0_1, GT_LOAD_P(GenVt_003cbac0_ptr, entry->f_0)->f_c)(entry, 0, 0, 0.0f);
    }
  }

  gen_callee_00360654(value2);
  return;
}
