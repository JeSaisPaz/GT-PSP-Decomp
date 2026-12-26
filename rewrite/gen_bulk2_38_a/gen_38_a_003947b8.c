/* GT PSP EBOOT 0x003947b8 - release a four-link reference chain and install the base vtable */
#include "gen_bulk2_38_a.h"

void gen_38_a_003947b8(GenObj_38_a_arg0_075034 *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  GenObj_38_a_003947b8_ptr *reference;
  s32 old_count;

  reference = GT_LOAD_P(GenObj_38_a_003947b8_ptr, object->f_28);
  GT_STORE_P(object->f_0 , gen_tbl_004bef78);
  if (reference != 0)
  {
    old_count = reference->f_4;
    reference->f_4 = old_count - 1;
    if (old_count == 1)
    {
      GT_LOAD_FN(GenVfn_003947b8_1, GT_LOAD_P(GenVt_003947b8_ptr, reference->f_0)->f_8)(reference, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10);
      old_count = reference->f_8;
      reference->f_8 = old_count - 1;
      if (old_count == 1)
      {
        GT_LOAD_FN(GenVfn_003947b8_1, GT_LOAD_P(GenVt_003947b8_ptr, reference->f_0)->f_c)(reference, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
      }
    }
  }
  reference = GT_LOAD_P(GenObj_38_a_003947b8_ptr, object->f_20);
  if (reference != 0)
  {
    old_count = reference->f_4;
    reference->f_4 = old_count - 1;
    if (old_count == 1)
    {
      GT_LOAD_FN(GenVfn_003947b8_1, GT_LOAD_P(GenVt_003947b8_ptr, reference->f_0)->f_8)(reference, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
      old_count = reference->f_8;
      reference->f_8 = old_count - 1;
      if (old_count == 1)
      {
        GT_LOAD_FN(GenVfn_003947b8_1, GT_LOAD_P(GenVt_003947b8_ptr, reference->f_0)->f_c)(reference, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
      }
    }
  }
  reference = GT_LOAD_P(GenObj_38_a_003947b8_ptr, object->f_14);
  if (reference != 0)
  {
    old_count = reference->f_4;
    reference->f_4 = old_count - 1;
    if (old_count == 1)
    {
      GT_LOAD_FN(GenVfn_003947b8_1, GT_LOAD_P(GenVt_003947b8_ptr, reference->f_0)->f_8)(reference, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
      old_count = reference->f_8;
      reference->f_8 = old_count - 1;
      if (old_count == 1)
      {
        GT_LOAD_FN(GenVfn_003947b8_1, GT_LOAD_P(GenVt_003947b8_ptr, reference->f_0)->f_c)(reference, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
      }
    }
  }
  reference = GT_LOAD_P(GenObj_38_a_003947b8_ptr, object->f_c);
  if (reference != 0)
  {
    old_count = reference->f_4;
    reference->f_4 = old_count - 1;
    if (old_count == 1)
    {
      GT_LOAD_FN(GenVfn_003947b8_1, GT_LOAD_P(GenVt_003947b8_ptr, reference->f_0)->f_8)(reference, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
      old_count = reference->f_8;
      reference->f_8 = old_count - 1;
      if (old_count == 1)
      {
        GT_LOAD_FN(GenVfn_003947b8_1, GT_LOAD_P(GenVt_003947b8_ptr, reference->f_0)->f_c)(reference, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
      }
    }
  }
  return;
}
