/* GT PSP EBOOT 0x0038ad98 - leaf helper */
#include "gen_bulk2_38_a.h"

void gen_38_a_0038ad98(GenObj_38_a_arg0_fb2324 *value)
{
  s32 offset;
  GenObj_38_a_0038ad98_ptr *entry;
  entry = GT_LOAD_P(GenObj_38_a_0038ad98_ptr, value->f_c);
  if (entry != 0)
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset != 1)
    {
      entry = GT_LOAD_P(GenObj_38_a_0038ad98_ptr, value->f_4);
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_0038ad98_1, GT_LOAD_P(GenVt_0038ad98_ptr, entry->f_0)->f_8)(entry);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset != 1)
    {
      entry = GT_LOAD_P(GenObj_38_a_0038ad98_ptr, value->f_4);
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_0038ad98_1, GT_LOAD_P(GenVt_0038ad98_ptr, entry->f_0)->f_c)(entry);
  }
  entry = GT_LOAD_P(GenObj_38_a_0038ad98_ptr, value->f_4);
  label_1:
  if ((entry != 0) && ((offset = entry->f_4, entry->f_4 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(GenVfn_0038ad98_1, GT_LOAD_P(GenVt_0038ad98_ptr, entry->f_0)->f_8)(entry);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_0038ad98_1, GT_LOAD_P(GenVt_0038ad98_ptr, entry->f_0)->f_c)(entry);
      return;
    }
  }

  return;
}
