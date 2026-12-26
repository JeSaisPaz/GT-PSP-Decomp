/* GT PSP EBOOT 0x0007e854 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_0007e854(GenObj_front_06_arg0_60d0bc *value, u32 value2)
{
  s32 offset;
  GenObj_front_06_0007e854_ptr *entry;
  entry = (void *) GT_LOAD_P(void, value->f_50_ptr);
  value->f_4c = 0;
  value->f_50 = 0;
  if (entry != 0)
  {
    offset = entry->f_4;
    entry->f_4 = offset + (-1);
    if (offset != 1)
    {
      offset = value->f_16f0;
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_0007e854_1, GT_LOAD_P(GenVt_0007e854_ptr, entry->f_0)->f_8)(entry, gt_ptr_from_u32(value2));
    offset = entry->f_8;
    entry->f_8 = offset + (-1);
    if (offset != 1)
    {
      offset = value->f_16f0;
      goto label_1;
    }
    GT_LOAD_FN(GenVfn_0007e854_1, GT_LOAD_P(GenVt_0007e854_ptr, entry->f_0)->f_c)(entry, 0);
  }
  offset = value->f_16f0;
  label_1:
  if ((-1) < offset)
  {
    entry = gen_callee_e3bb4c_00067080(value2);
    GT_LOAD_FN(GenVfn_0007e854_2, GT_LOAD_P(GenVt_0007e854_ptr, entry->f_0)->f_24)(entry, value->f_16f0_u32);
    value->f_16f0_u32 = 0xffffffff;
  }

  return;
}
