/* GT PSP EBOOT 0x00081790 - leaf helper */
#include "gen_sg2_t7.h"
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

void gen_sg2_t7_00081790(GenObj_sg2_t7_arg0_a5cc42 *value, GenObj_sg2_t7_arg1_c76783 *object2)
{
  GenFrame_00081790 frame;
  u32 result;
  GenObj_sg2_t7_00081790_tmp2 *entry;
  GenObj_sg2_t7_00081790_ptr *entry2;
  GenObj_sg2_t7_00081790_tmp3 *entry3;
  s32 idx;
  if (value->f_7a < 1)
  {
    entry2 = GT_LOAD_P(GenObj_sg2_t7_00081790_ptr, value->f_48);
    idx = 0;
    if (entry2 == 0)
    {
      entry = GT_LOAD_P(GenObj_sg2_t7_00081790_tmp2, value->f_40);
    }
    else
    {
      idx = GT_LOAD_FN(GenVfn_00081790_1, GT_LOAD_P(GenVt_00081790_ptr, entry2->f_0)->f_4c)(entry2, 0);
      entry = GT_LOAD_P(GenObj_sg2_t7_00081790_tmp2, value->f_40);
    }
    if ((entry == 0) || ((entry3 = (GenObj_sg2_t7_00081790_tmp3 *) (((u8 *) GT_LOAD_P(GenObj_sg2_t7_00081790_tmp3, entry->f_30)) + (idx * 0x30)), entry3 == 0)))
    {
      object2->f_0 = GenBitsF32((u32) 0);
      object2->f_8 = GenBitsF32((u32) 0);
      object2->f_4 = GenBitsF32((u32) 0);
      return;
    }
    frame.f_20 = entry3->f_4;
    frame.f_18 = entry3->f_c;
    frame.f_1c = entry3->f_8;
    entry2 = GT_LOAD_P(GenObj_sg2_t7_00081790_ptr, value->f_48);
    frame.f_14 = 0x3f800000;
    if (entry2 != 0)
    {
      result = GT_LOAD_FN(GenVfn_00081790_2, GT_LOAD_P(GenVt_00081790_ptr, entry2->f_0)->f_58)(entry2, 0);
      gen_callee_868eeb_00346774(&frame.f_20, result, &frame.f_20);
    }
  }
  else
  {
    gen_callee_f8fb9b_000814dc(value, &frame.f_20, 0);
  }
  gen_callee_75c719_00346774(&frame.f_20, value, &frame.f_20);
  object2->f_4 = GenBitsF32((u32) frame.f_1c);
  object2->f_0 = GenBitsF32((u32) frame.f_20);
  object2->f_8 = GenBitsF32((u32) frame.f_18);
  return;
}
