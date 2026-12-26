/* GT PSP EBOOT 0x0009e074 - leaf helper */
#include "gen_sg2_b6.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"

void gen_sg2_b6_0009e074(GenObj_sg2_b6_arg0_b92e52 *value, s32 value2, u32 value3, u32 value4, u32 value5, u32 value6)
{
  void *handle;
  GenObj_sg2_b6_0009e074_ptr *entry;
  GenObj_sg2_b6_0009e074_tmp2 *entry2;
  if (value2 == 0)
  {
    if (value->f_40 == '\0')
    {
      entry2 = GT_LOAD_P(GenObj_sg2_b6_0009e074_tmp2, value->f_54);
      goto label_1;
    }
    if (GT_LOAD_P(GenObj_sg2_b6_0009e074_ptr, value->f_44) != 0)
    {
      GT_LOAD_FN(GenVfn_0009e074_1, GT_LOAD_P(GenVt_0009e074_obj1, ((GenObj_sg2_b6_0009e074_obj1 *) GT_LOAD_P(GenObj_sg2_b6_0009e074_ptr, value->f_44))->f_0)->f_4)(((GenObj_sg2_b6_0009e074_obj1 *) GT_LOAD_P(GenObj_sg2_b6_0009e074_ptr, value->f_44)), gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), value5, value6);
    }
    entry = gen_callee_0c0786_0035e344(4);
    GT_STORE_P(entry->f_0 , gen_tbl_004bef00);
    GT_STORE_P(value->f_44_ptr1 , entry);
    value->f_40 = 0;
  }
  else
  {
    value->f_48 = value2;
    if (value->f_40 == '\0')
    {
      if (GT_LOAD_P(GenObj_sg2_b6_0009e074_ptr, value->f_44) != 0)
      {
        GT_LOAD_FN(GenVfn_0009e074_1, GT_LOAD_P(GenVt_0009e074_obj1, ((GenObj_sg2_b6_0009e074_obj1 *) GT_LOAD_P(GenObj_sg2_b6_0009e074_ptr, value->f_44))->f_0)->f_4)(((GenObj_sg2_b6_0009e074_obj1 *) GT_LOAD_P(GenObj_sg2_b6_0009e074_ptr, value->f_44)), gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), value5, value6);
      }
      handle = gen_callee_0c0786_0035e344(8);
      gen_callee_7d6144_000abaf0(handle);
      GT_STORE_P(value->f_44_ptr2 , handle);
      value->f_40 = 1;
    }
    GT_LOAD_P(GenObj_sg2_b6_0009e074_ptr, value->f_44)->f_4 = value2;
  }
  entry2 = GT_LOAD_P(GenObj_sg2_b6_0009e074_tmp2, value->f_54);
  label_1:
  GT_STORE_P(entry2->f_14_ptr1 , GT_LOAD_P(GenObj_sg2_b6_0009e074_ptr, value->f_44));

  GT_STORE_P(GT_LOAD_P(GenObj_sg2_b6_0009e074_tmp2, value->f_54)->f_18_ptr1 , GT_LOAD_P(GenObj_sg2_b6_GenObjNest_0009e074_3, value->f_50));
  gen_callee_5baeea_00149094(GT_LOAD_P(GenObj_sg2_b6_0009e074_tmp2, value->f_54), value->f_18, value3, 1);
  if (GT_LOAD_P(GenObj_sg2_b6_GenObjNest_0009e074_3, value->f_50) != 0)
  {
    GT_LOAD_P(GenObj_sg2_b6_GenObjNest_0009e074_3, value->f_50)->f_14 = value2;
    GT_LOAD_P(GenObj_sg2_b6_GenObjNest_0009e074_3, value->f_50)->f_20 = 1;
  }
  return;
}
