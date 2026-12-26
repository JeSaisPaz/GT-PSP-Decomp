/* GT PSP EBOOT 0x0021c858 - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_21_0021c858(GenObj_save_21_arg0_9a5749 *value)
{
  GenObj_save_21_0021c858_ptr *entry;
  s32 state;
  state = value->f_18;
  entry = (void *) GT_LOAD_P(void, value->f_14_ptr);
  value->f_18_u32 = 0;
  value->f_14 = 0;
  if (state == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_0021c858_1, GT_LOAD_P(GenVt_0021c858_ptr, entry->f_0)->f_34)(entry, state);
  GT_LOAD_FN(GenVfn_0021c858_2, GT_LOAD_P(GenVt_0021c858_ptr, entry->f_0)->f_38)(entry, state);
  return;
}
