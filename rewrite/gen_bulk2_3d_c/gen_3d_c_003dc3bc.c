/* GT PSP EBOOT 0x003dc3bc - tear down the embedded reference chain and install base vtables */
#include "gen_bulk2_3d_c.h"

void gen_3d_c_003dc3bc(GenObj_3d_c_arg0_1b6bae *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  GenObj_3d_c_003dc3bc_ptr *reference;
  s32 old_count;

  reference = GT_LOAD_P(GenObj_3d_c_003dc3bc_ptr, object->f_44);
  GT_STORE_P(object->f_0 , gen_tbl_004c2850);
  if (reference != 0)
  {
    old_count = reference->f_4;
    reference->f_4 = old_count - 1;
    if (old_count == 1)
    {
      GT_LOAD_FN(GenVfn_003dc3bc_1, GT_LOAD_P(GenVt_003dc3bc_ptr, reference->f_0)->f_8)(reference, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10);
      old_count = reference->f_8;
      reference->f_8 = old_count - 1;
      if (old_count == 1)
      {
        GT_LOAD_FN(GenVfn_003dc3bc_1, GT_LOAD_P(GenVt_003dc3bc_ptr, reference->f_0)->f_c)(reference, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
      }
    }
  }
  GT_STORE_P(object->f_0 , gen_tbl_004c2838);
  gen_callee_00324dc4((u8 *)object + 0x18);
  reference = GT_LOAD_P(GenObj_3d_c_003dc3bc_ptr, object->f_10);
  if (reference != 0)
  {
    old_count = reference->f_4;
    reference->f_4 = old_count - 1;
    if (old_count == 1)
    {
      GT_LOAD_FN(GenVfn_003dc3bc_1, GT_LOAD_P(GenVt_003dc3bc_ptr, reference->f_0)->f_8)(reference, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
      old_count = reference->f_8;
      reference->f_8 = old_count - 1;
      if (old_count == 1)
      {
        GT_LOAD_FN(GenVfn_003dc3bc_1, GT_LOAD_P(GenVt_003dc3bc_ptr, reference->f_0)->f_c)(reference, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
      }
    }
  }
  reference = GT_LOAD_P(GenObj_3d_c_003dc3bc_ptr, object->f_8);
  if (reference != 0)
  {
    old_count = reference->f_4;
    reference->f_4 = old_count - 1;
    if (old_count == 1)
    {
      GT_LOAD_FN(GenVfn_003dc3bc_1, GT_LOAD_P(GenVt_003dc3bc_ptr, reference->f_0)->f_8)(reference, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
      old_count = reference->f_8;
      reference->f_8 = old_count - 1;
      if (old_count == 1)
      {
        GT_LOAD_FN(GenVfn_003dc3bc_1, GT_LOAD_P(GenVt_003dc3bc_ptr, reference->f_0)->f_c)(reference, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f);
      }
    }
  }
  return;
}
