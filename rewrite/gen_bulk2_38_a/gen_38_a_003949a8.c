/* GT PSP EBOOT 0x003949a8 - release a four-link reference chain, install the base vtable and clean up */
#include "gen_bulk2_38_a.h"

void gen_38_a_003949a8(GenObj_38_a_arg0_af3ba8 *object, u32 value2, u32 value3)
{
  GenObj_38_a_003949a8_ptr *reference;
  s32 old_count;

  reference = GT_LOAD_P(GenObj_38_a_003949a8_ptr, object->f_28);
  GT_STORE_P(object->f_0 , gen_tbl_004bef78);
  if (reference != 0)
  {
    old_count = reference->f_4;
    reference->f_4 = old_count - 1;
    if (old_count == 1)
    {
      GT_LOAD_FN(GenVfn_003949a8_1, GT_LOAD_P(GenVt_003949a8_ptr, reference->f_0)->f_8)(reference, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3));
      old_count = reference->f_8;
      reference->f_8 = old_count - 1;
      if (old_count == 1)
      {
        GT_LOAD_FN(GenVfn_003949a8_1, GT_LOAD_P(GenVt_003949a8_ptr, reference->f_0)->f_c)(reference, 0, 0);
      }
    }
  }
  reference = GT_LOAD_P(GenObj_38_a_003949a8_ptr, object->f_20);
  if (reference != 0)
  {
    old_count = reference->f_4;
    reference->f_4 = old_count - 1;
    if (old_count == 1)
    {
      GT_LOAD_FN(GenVfn_003949a8_1, GT_LOAD_P(GenVt_003949a8_ptr, reference->f_0)->f_8)(reference, 0, 0);
      old_count = reference->f_8;
      reference->f_8 = old_count - 1;
      if (old_count == 1)
      {
        GT_LOAD_FN(GenVfn_003949a8_1, GT_LOAD_P(GenVt_003949a8_ptr, reference->f_0)->f_c)(reference, 0, 0);
      }
    }
  }
  reference = GT_LOAD_P(GenObj_38_a_003949a8_ptr, object->f_14);
  if (reference != 0)
  {
    old_count = reference->f_4;
    reference->f_4 = old_count - 1;
    if (old_count == 1)
    {
      GT_LOAD_FN(GenVfn_003949a8_1, GT_LOAD_P(GenVt_003949a8_ptr, reference->f_0)->f_8)(reference, 0, 0);
      old_count = reference->f_8;
      reference->f_8 = old_count - 1;
      if (old_count == 1)
      {
        GT_LOAD_FN(GenVfn_003949a8_1, GT_LOAD_P(GenVt_003949a8_ptr, reference->f_0)->f_c)(reference, 0, 0);
      }
    }
  }
  reference = GT_LOAD_P(GenObj_38_a_003949a8_ptr, object->f_c);
  if (reference != 0)
  {
    old_count = reference->f_4;
    reference->f_4 = old_count - 1;
    if (old_count == 1)
    {
      GT_LOAD_FN(GenVfn_003949a8_1, GT_LOAD_P(GenVt_003949a8_ptr, reference->f_0)->f_8)(reference, 0, 0);
      old_count = reference->f_8;
      reference->f_8 = old_count - 1;
      if (old_count == 1)
      {
        GT_LOAD_FN(GenVfn_003949a8_1, GT_LOAD_P(GenVt_003949a8_ptr, reference->f_0)->f_c)(reference, 0, 0);
      }
    }
  }
  gen_callee_00360654(object);
  return;
}
