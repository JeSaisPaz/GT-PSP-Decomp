/* GT PSP EBOOT 0x0006fea0 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0006fea0(GenObj_front_06_arg0_1f487c *value)
{
  s32 offset;
  GenObj_front_06_0006fea0_ptr *entry;
  entry = GT_LOAD_P(GenObj_front_06_0006fea0_ptr, value->f_18);
  if (entry != 0)
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset != 1)
    {
      entry = GT_LOAD_P(GenObj_front_06_0006fea0_ptr, value->f_10);
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_0006fea0_1, GT_LOAD_P(GenVt_0006fea0_ptr, entry->f_0)->f_8)(entry);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset != 1)
    {
      entry = GT_LOAD_P(GenObj_front_06_0006fea0_ptr, value->f_10);
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_0006fea0_1, GT_LOAD_P(GenVt_0006fea0_ptr, entry->f_0)->f_c)(entry);
  }
  entry = GT_LOAD_P(GenObj_front_06_0006fea0_ptr, value->f_10);
  label_1:
  if ((entry != 0) && ((offset = entry->f_4, entry->f_4 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(GenVfn_0006fea0_1, GT_LOAD_P(GenVt_0006fea0_ptr, entry->f_0)->f_8)(entry);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_0006fea0_1, GT_LOAD_P(GenVt_0006fea0_ptr, entry->f_0)->f_c)(entry);
      return;
    }
  }

  return;
}
