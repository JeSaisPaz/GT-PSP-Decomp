/* GT PSP EBOOT 0x00067600 - leaf helper */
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

u32 gen_sg2_b3_00067600(void)
{
  s32 offset;
  GenObj_sg2_b3_00067600_ptr *entry;
  GenObj_sg2_b3_00067600_ptr2 *entry2;
  gen_callee_a875ed_003304e0(gen_arru8_004dee30);
  offset = GenSrem(gen_data_004dee88 + 1, 4) * 0xc;
  while (entry = (void *) (GT_LOAD_P(u32, *((GT_PTR32(u32) *) ((GT_PTR32(u32) *) (((u8 *) gen_arru32ptr_004dee5c) + offset))))), entry != 0)
  {
    entry2 = GT_LOAD_P(GenObj_sg2_b3_00067600_ptr2, entry->f_0);
    gen_callee_53745d_0031bc48((u8 *) (((u8 *) gen_arru8_004dee58) + offset), entry);
    if (entry2 != 0)
    {
      GT_LOAD_FN(GenVfn_00067600_1, GT_LOAD_P(GenVt_00067600_ptr2, entry2->f_0)->f_4)(entry2);
    }
  }

  gen_data_004dee88 = GenSrem(gen_data_004dee88 + 1, 4);
  return gen_callee_bdf83c_0033057c(gen_arru8_004dee30);
}
