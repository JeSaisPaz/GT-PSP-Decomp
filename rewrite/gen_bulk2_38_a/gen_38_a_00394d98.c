/* GT PSP EBOOT 0x00394d98 - release the secondary object and four-link chain, then install base vtables */
#include "gen_bulk2_38_a.h"

void gen_38_a_00394d98(GenObj_38_a_arg0_26f17c *object)
{
  GenObj_38_a_00394d98_ptr *reference;
  s32 old_count;

  GT_STORE_P(object->f_0 , gen_tbl_004bbbc8);
  if (object->f_8 != 0)
  {
    gen_callee_002f35a0(gt_ptr_from_u32(*((u32 *) (((void *) object) + 8))));
  }
  reference = GT_LOAD_P(GenObj_38_a_00394d98_ptr, object->f_28);
  GT_STORE_P(object->f_0 , gen_tbl_004bef78);
  if (reference != 0)
  {
    old_count = reference->f_4;
    reference->f_4 = old_count - 1;
    if (old_count == 1)
    {
      GT_LOAD_FN(GenVfn_00394d98_1, GT_LOAD_P(GenVt_00394d98_ptr, reference->f_0)->f_8)(reference);
      old_count = reference->f_8;
      reference->f_8 = old_count - 1;
      if (old_count == 1)
      {
        GT_LOAD_FN(GenVfn_00394d98_1, GT_LOAD_P(GenVt_00394d98_ptr, reference->f_0)->f_c)(reference);
      }
    }
  }
  reference = GT_LOAD_P(GenObj_38_a_00394d98_ptr, object->f_20);
  if (reference != 0)
  {
    old_count = reference->f_4;
    reference->f_4 = old_count - 1;
    if (old_count == 1)
    {
      GT_LOAD_FN(GenVfn_00394d98_1, GT_LOAD_P(GenVt_00394d98_ptr, reference->f_0)->f_8)(reference);
      old_count = reference->f_8;
      reference->f_8 = old_count - 1;
      if (old_count == 1)
      {
        GT_LOAD_FN(GenVfn_00394d98_1, GT_LOAD_P(GenVt_00394d98_ptr, reference->f_0)->f_c)(reference);
      }
    }
  }
  reference = GT_LOAD_P(GenObj_38_a_00394d98_ptr, object->f_14);
  if (reference != 0)
  {
    old_count = reference->f_4;
    reference->f_4 = old_count - 1;
    if (old_count == 1)
    {
      GT_LOAD_FN(GenVfn_00394d98_1, GT_LOAD_P(GenVt_00394d98_ptr, reference->f_0)->f_8)(reference);
      old_count = reference->f_8;
      reference->f_8 = old_count - 1;
      if (old_count == 1)
      {
        GT_LOAD_FN(GenVfn_00394d98_1, GT_LOAD_P(GenVt_00394d98_ptr, reference->f_0)->f_c)(reference);
      }
    }
  }
  reference = GT_LOAD_P(GenObj_38_a_00394d98_ptr, object->f_c);
  if (reference != 0)
  {
    old_count = reference->f_4;
    reference->f_4 = old_count - 1;
    if (old_count == 1)
    {
      GT_LOAD_FN(GenVfn_00394d98_1, GT_LOAD_P(GenVt_00394d98_ptr, reference->f_0)->f_8)(reference);
      old_count = reference->f_8;
      reference->f_8 = old_count - 1;
      if (old_count == 1)
      {
        GT_LOAD_FN(GenVfn_00394d98_1, GT_LOAD_P(GenVt_00394d98_ptr, reference->f_0)->f_c)(reference);
      }
    }
  }
  gen_callee_00360654(object);
  return;
}
