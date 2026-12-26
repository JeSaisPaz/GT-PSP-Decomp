/* GT PSP EBOOT 0x0035e260 - leaf helper */
#include "gen_bulk2_33_g.h"

void gen_33_g_0035e260(void)
{
  GenObj_33_g_0035e260_ptr *entry;
  s32 offset;
  s32 state;
  GenObj_33_g_0035e260_tmp3 *entry2;
  entry = gen_callee_0035e178();
  entry2 = GT_LOAD_P(GenObj_33_g_0035e260_tmp3, entry->f_0);
  if (entry2 == 0)
  {
    return;
  }
  if (entry2->f_30 == 0x432b2b00)
  {
    if (entry2->f_34 == 0x474e5543)
    {
      offset = entry2->f_14;
      state = offset + (-1);
      if (offset < 0)
      {
        if ((offset + 1) == 0)
        {
          entry2->f_14_u32 = 0;
          GT_STORE_P(entry->f_0 , GT_LOAD_P(void, entry2->f_10));
          return;
        }
        entry2->f_14 = offset + 1;
        return;
      }
      if (state == 0)
      {
        GT_STORE_P(entry->f_0 , GT_LOAD_P(void, entry2->f_10));
        gen_callee_0036f3f0(&entry2->f_30);
        return;
      }
      if (state < 0)
      {
        gen_callee_0036059c();
      }
      entry2->f_14 = state;
      return;
    }
    GT_STORE_P(entry->f_0 , 0);
  }
  else
  {
    GT_STORE_P(entry->f_0 , 0);
  }
  gen_callee_0036f3f0(&entry2->f_30);
  return;
}
