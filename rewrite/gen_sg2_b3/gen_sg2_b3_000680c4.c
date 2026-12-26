/* GT PSP EBOOT 0x000680c4 - leaf helper */
#include "gen_sg2_b3.h"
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

void gen_sg2_b3_000680c4(GenObj_sg2_b3_arg0_df89e1 *value)
{
  GenObj_sg2_b3_000680c4_ptr *entry;
  if (GT_LOAD_P(GenObj_sg2_b3_000680c4_ptr, value->f_4)->f_6c == 0)
  {
    entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b3_000680c4_ptr, value->f_4)->f_4_ptr1);
  }
  else
  {
    gen_callee_bda1f7_000ac754(gt_ptr_from_u32(*((u32 *) (((u8 *) gt_ptr_from_u32(*((u32 *) (((u8 *) value) + 0x4)))) + 0x6c))));
    entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b3_000680c4_ptr, value->f_4)->f_4_ptr1);
  }
  for (; entry != 0; entry = GT_LOAD_P(GenObj_sg2_b3_000680c4_ptr, entry->f_8))
  {
    GT_LOAD_FN(GenVfn_000680c4_1, GT_LOAD_P(GenVt_000680c4_obj1, ((GenObj_sg2_b3_000680c4_obj1 *) ((void *) GT_LOAD_P(void, entry->f_0)))->f_0)->f_10)(((GenObj_sg2_b3_000680c4_obj1 *) ((void *) GT_LOAD_P(void, entry->f_0))));
  }

  return;
}
