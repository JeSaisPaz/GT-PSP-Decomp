/* GT PSP EBOOT 0x00096100 - leaf helper */
#include "gen_sg2_b5.h"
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

void gen_sg2_b5_00096100(GenObj_sg2_b5_arg0_a606dd *value)
{
  GenObj_sg2_b5_00096100_tmp *entry;
  GenObj_sg2_b5_00096100_ptr *entry2;
  GenObj_sg2_b5_00096100_tmp2 *entry3;
  entry3 = GT_LOAD_P(GenObj_sg2_b5_00096100_tmp2, value->f_68);
  if (entry3 != 0)
  {
    entry2 = GT_LOAD_P(GenObj_sg2_b5_00096100_ptr, entry3->f_68);
    gen_callee_c9f45a_002f53dc(entry2->f_0, entry2, gen_tbl_00485a88, 0xe);
    GT_STORE_P(entry2->f_4_ptr2 , ((void *) value) + 0xb0c);
    entry = 0;
    if (entry3->f_48 == 0)
    {
      if (GT_LOAD_P(GenObj_sg2_b5_00096100_tmp, value->f_20) != 0)
      {
        entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b5_00096100_tmp, value->f_20)->f_8_ptr1);
      }
      entry3->f_48_u32 = entry->f_48;
      gen_callee_e34afb_002f4eb4(entry3, 0);
      return;
    }
  }
  return;
}
