/* GT PSP EBOOT 0x000795f4 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_000795f4(GenObj_front_06_arg0_9c55e6 *value)
{
  s32 offset;
  GenObj_front_06_000795f4_ptr *entry;
  gen_callee_83fb41_000793bc(value);
  entry = GT_LOAD_P(GenObj_front_06_000795f4_ptr, value->f_5c);
  if (entry != 0)
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset != 1)
    {
      entry = GT_LOAD_P(GenObj_front_06_000795f4_ptr, value->f_54);
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_000795f4_1, GT_LOAD_P(GenVt_000795f4_ptr, entry->f_0)->f_8)(entry);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset != 1)
    {
      entry = GT_LOAD_P(GenObj_front_06_000795f4_ptr, value->f_54);
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_000795f4_1, GT_LOAD_P(GenVt_000795f4_ptr, entry->f_0)->f_c)(entry);
  }
  entry = GT_LOAD_P(GenObj_front_06_000795f4_ptr, value->f_54);
  label_1:
  if ((entry != 0) && ((offset = entry->f_4, entry->f_4 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(GenVfn_000795f4_1, GT_LOAD_P(GenVt_000795f4_ptr, entry->f_0)->f_8)(entry);
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(GenVfn_000795f4_1, GT_LOAD_P(GenVt_000795f4_ptr, entry->f_0)->f_c)(entry);
      return;
    }
  }

  return;
}
