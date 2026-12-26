/* GT PSP EBOOT 0x00273020 - leaf helper */
#include "gen_bulk2_26_b.h"

u32 gen_26_b_00273020(u32 value, GenObj_26_b_arg1_77fd72 *object2, u32 value3)
{
  GenFrame_00273020 frame;
  s32 state;
  GenObj_26_b_00273020_ptr *entry;
  state = GT_LOAD_FN(GenVfn_00273020_1, GT_LOAD_P(GenVt_00273020_object2, object2->f_0)->f_78)(object2, object2, gt_ptr_from_u32(value3));
  if (state == 0)
  {
    state = GT_LOAD_FN(GenVfn_00273020_1, GT_LOAD_P(GenVt_00273020_object2, object2->f_0)->f_90)(object2, 0, 0);
    if (state == 0)
    {
      state = GT_LOAD_FN(GenVfn_00273020_2, GT_LOAD_P(GenVt_00273020_object2, object2->f_0)->f_ac)(object2, object2);
      if (state == 0)
      {
        gen_callee3_00257ab8(value, gen_arrs32_004f2ed8, 0, 0);
      }
      else
      {
        GT_LOAD_FN(GenVfn_00273020_3, GT_LOAD_P(GenVt_00273020_object2, object2->f_0)->f_b0)(value, object2, 0, 0);
      }
    }
    else
    {
      GT_LOAD_FN(GenVfn_00273020_4, GT_LOAD_P(GenVt_00273020_object2, object2->f_0)->f_a8)(value, object2);
    }
  }
  else
  {
    entry = gen_callee_0035e344(0x14);
    GT_STORE_P(entry->f_0 , gen_tbl_004cdf30);
    gen_callee_00272aa0(((void *) entry) + 4);
    GT_STORE_P(entry->f_0 , gen_tbl_004ce2b8);
    GT_STORE_P(frame.f_20[0] , object2);
    gen_callee4_00257ab8(((void *) entry) + 8, frame.f_20);
    entry->f_c = 0;
    entry->f_10 = 0;
    gen_callee_002811cc(value, entry);
  }
  return value;
}
