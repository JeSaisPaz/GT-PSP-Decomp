/* GT PSP EBOOT 0x00067f44 - leaf helper */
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

void gen_sg2_b3_00067f44(GenObj_sg2_b3_arg0_f5fe0b *value, void *value2)
{
  GenObj_sg2_b3_00067f44_ptr *entry;
  void *handle;
  s32 state;
  GenObj_sg2_b3_00067f44_ptr2 *entry2;
  entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b3_00067f44_ptr, value->f_4)->f_4_ptr1);
  label_1:
  if (entry == 0)
  {
    return;
  }

  entry2 = GT_LOAD_P(GenObj_sg2_b3_00067f44_ptr2, entry->f_0);
  entry = GT_LOAD_P(GenObj_sg2_b3_00067f44_ptr, entry->f_8);
  if (value2 != 0)
    goto label_2;
  goto label_3;
  label_2:
  handle = (void *) GT_LOAD_FN(GenVfn_00067f44_1, GT_LOAD_P(GenVt_00067f44_ptr2, entry2->f_0)->f_c)(entry2);

  state = gen_callee_02250e_003778c4(handle, value2);
  if (state == 0)
  {
    label_3:
    gen_callee_3becd4_00066b7c(entry2);

  }
  goto label_1;
}
