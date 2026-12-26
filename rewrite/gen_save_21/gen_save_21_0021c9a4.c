/* GT PSP EBOOT 0x0021c9a4 - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_21_0021c9a4(float fvalue, GenObj_save_21_arg1_f4515c *value2)
{
  s32 state;
  GenObj_save_21_0021c9a4_ptr *entry;
  state = value2->f_18;
  if (state != 0)
  {
    entry = GT_LOAD_P(GenObj_save_21_0021c9a4_ptr, value2->f_14);
    GT_LOAD_FN(GenVfn_0021c9a4_1, GT_LOAD_P(GenVt_0021c9a4_ptr, entry->f_0)->f_34)(entry, state, fvalue);
    if (fvalue <= 0.0f)
    {
      GT_LOAD_FN(GenVfn_0021c9a4_1, GT_LOAD_P(GenVt_0021c9a4_ptr, entry->f_0)->f_38)(entry, state, 0.0f);
      value2->f_18_u32 = 0;
    }
  }
  return;
}
