/* GT PSP EBOOT 0x0035e50c - leaf helper */
#include "gen_bulk2_33_g.h"

void gen_33_g_0035e50c(void)
{
  GenObj_33_g_0035e50c_ptr *entry;
  GenObj_33_g_0035e50c_tmp *entry2;
  entry = gen_callee_0035e100();
  entry2 = GT_LOAD_P(GenObj_33_g_0035e50c_tmp, entry->f_0);
  entry->f_4 = entry->f_4 + 1;
  if (entry2 != 0)
  {
    if (entry2->f_30 == 0x432b2b00)
    {
      if (entry2->f_34 == 0x474e5543)
      {
        entry2->f_14 = -entry2->f_14;
      }
      else
      {
        GT_STORE_P(entry->f_0 , 0);
      }
    }
    else
    {
      GT_STORE_P(entry->f_0 , 0);
    }
    gen_callee_00371b04(&entry2->f_30, 0, 0, 0);
    gen_callee_0035e198(&entry2->f_30);
  }
  gen_callee_0036059c();
}
