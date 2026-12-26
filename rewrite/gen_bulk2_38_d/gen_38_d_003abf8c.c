/* GT PSP EBOOT 0x003abf8c - leaf helper */
#include "gen_bulk2_38_d.h"

void gen_38_d_003abf8c(GenObj_38_d_arg0_be26e0 *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  s32 offset;
  GenObj_38_d_003abf8c_ptr *entry;
  entry = GT_LOAD_P(GenObj_38_d_003abf8c_ptr, object->f_28);
  GT_STORE_P(object->f_0 , gen_tbl_004bef78);
  if (entry == 0)
  {
    label_1:
    entry = GT_LOAD_P(GenObj_38_d_003abf8c_ptr, object->f_20);

  }
  else
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_003abf8c_1, GT_LOAD_P(GenVt_003abf8c_ptr, entry->f_0)->f_8)(entry, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10);
      offset = entry->f_8;
      entry->f_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(GenVfn_003abf8c_1, GT_LOAD_P(GenVt_003abf8c_ptr, entry->f_0)->f_c)(entry, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
        goto label_1;
      }
      entry = GT_LOAD_P(GenObj_38_d_003abf8c_ptr, object->f_20);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_38_d_003abf8c_ptr, object->f_20);
    }
  }
  if (entry == 0)
  {
    label_2:
    entry = GT_LOAD_P(GenObj_38_d_003abf8c_ptr, object->f_14);

  }
  else
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_003abf8c_1, GT_LOAD_P(GenVt_003abf8c_ptr, entry->f_0)->f_8)(entry, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
      offset = entry->f_8;
      entry->f_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(GenVfn_003abf8c_1, GT_LOAD_P(GenVt_003abf8c_ptr, entry->f_0)->f_c)(entry, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
        goto label_2;
      }
      entry = GT_LOAD_P(GenObj_38_d_003abf8c_ptr, object->f_14);
    }
    else
    {
      entry = GT_LOAD_P(GenObj_38_d_003abf8c_ptr, object->f_14);
    }
  }
  if (entry != 0)
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset != 1)
    {
      entry = GT_LOAD_P(GenObj_38_d_003abf8c_ptr, object->f_c);
      goto label_3;
    }
    GT_LOAD_FN(GenVfn_003abf8c_1, GT_LOAD_P(GenVt_003abf8c_ptr, entry->f_0)->f_8)(entry, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset != 1)
    {
      entry = GT_LOAD_P(GenObj_38_d_003abf8c_ptr, object->f_c);
      goto label_3;
    }
    GT_LOAD_FN(GenVfn_003abf8c_1, GT_LOAD_P(GenVt_003abf8c_ptr, entry->f_0)->f_c)(entry, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
  }
  entry = GT_LOAD_P(GenObj_38_d_003abf8c_ptr, object->f_c);
  label_3:
  if ((entry != 0) && ((offset = entry->f_4, entry->f_4 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(GenVfn_003abf8c_1, GT_LOAD_P(GenVt_003abf8c_ptr, entry->f_0)->f_8)(entry, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_003abf8c_1, GT_LOAD_P(GenVt_003abf8c_ptr, entry->f_0)->f_c)(entry, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
      return;
    }
  }

  return;
}
